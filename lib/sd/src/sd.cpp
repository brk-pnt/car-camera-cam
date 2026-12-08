#include <EEPROM.h>
#include <FS.h>
#include <SD_MMC.h>
#include "esp_log.h"
#include <cstring>

#include "sd/sd.hpp"

#define TAG "SD"

SD::SD()
    : actualDirName("")
    , actualFileName(0)
    , dirNameLoadedFromEEPROM(false)
    , isConnected(false) {}
///////////////////////////////////////////////////////////////////////////////////////////////
void SD::loadDirNameEEPROM()
{
    ESP_LOGD(TAG, "from EEPROM: ");
    EEPROM.begin(1);
    actualDirName = EEPROM.read(0);
}
void SD::storeDirNameEEPROM()
{
    EEPROM.write(0, actualDirName.toUint());
    EEPROM.commit();
}

bool SD::loadDirNameFS()
{
    ESP_LOGD(TAG, "from FS: ");
    File root = SD_MMC.open("/");
    if(!root){
        ESP_LOGD(TAG, "[SD]: Failed to open root");
        return false;
    }

    File file = root.openNextFile();
    while(file)
    {
        if(file.isDirectory())
        {
            DirName dirName(file.name());
            // if is younger
            if(dirName < actualDirName)
            {
                actualDirName = dirName;
            }
        }
        file = root.openNextFile();
    }
    return true;
}

void SD::loadDirName()
{
    ESP_LOGD(TAG, "[SD]: Loading Dir: ");
    if(!loadDirNameFS())
    {
        loadDirNameEEPROM();
        dirNameLoadedFromEEPROM = true;
    }
    ESP_LOGD(TAG, actualDirName.toString());
}

void SD::storeDirName()
{
    if(!dirNameLoadedFromEEPROM) { return; }
    storeDirNameEEPROM();
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool SD::connect()
{
    if(isConnected)
    {
        return true;
    }
    isConnected = false;
    //SD_MMC.setPins();

    if (!SD_MMC.begin("/sdcard", true))
    { // true enables 1-bit mode to free up GPIOs
        ESP_LOGD(TAG, "[SD]: Card Mount Failed");
        return false;
    }
    ESP_LOGD(TAG, "[SD]: SD begin");

    uint8_t cardType = SD_MMC.cardType();
    if(cardType == CARD_NONE)
    {
        ESP_LOGD(TAG, "[SD]: No Card attached");
        return false;
    }

    ESP_LOGD(TAG, "[SD]: Connected");
    isConnected = true;
    return true;
}
void SD::disconnect()
{
    if(!isConnected) { return; }
    SD_MMC.end();
    isConnected = false;
    ESP_LOGD(TAG, "[SD]:  Disconnected");
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool SD::createDir()
{
    ++actualDirName;

    if(!SD_MMC.mkdir("/" + actualDirName.toString()))
    {
        ESP_LOGD(TAG, "[SD]: Cannot create directory");
        return false;
    }

    ESP_LOGD(TAG, "[SD]: Created directory: /" + actualDirName.toString());
    actualFileName=0;
    return true;
}

bool SD::removeOldest()
{
    File root = SD_MMC.open("/");
    if(!root){
        ESP_LOGD(TAG, "[SD]: Failed to open root");
        return false;
    }

    File file = root.openNextFile();
    DirName oldestDirName = actualDirName;
    while(file)
    {
        if(file.isDirectory())
        {
            DirName dirName = file.name();
            if(dirName > oldestDirName)
            {
                oldestDirName = dirName;
            }
        }
        file = root.openNextFile();
    }
    if(!SD_MMC.rmdir("/" + oldestDirName.toString()))
    {
        ESP_LOGD(TAG, "[SD]: Failed to Remove Dir: " + oldestDirName.toString());
        return false;
    }
    ESP_LOGD(TAG, "[SD]: Removed Dir: " + oldestDirName.toString());
    return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool SD::storeBuffer(const uint16_t bufferSize, const uint8_t* buffer)
{
    if(buffer == nullptr)
    {
        ESP_LOGD(TAG, "[SD]: Write to file camera buffer is null");
        return false;
    }
    // open and create
    std::string fullPath = "/" + actualDirName.toString() + "/" + String(actualFileName) + ".jpeg";
    File file = SD_MMC.open(fullPath.c_str(), FILE_WRITE);
    if(!file)
    {
        ESP_LOGD(TAG, "[SD]: Cannot open file " + fullPath);
        return false;
    }
    // check if whole buffer fits
    if(SD_MMC.totalBytes() - SD_MMC.usedBytes() < bufferSize)
    {
        if(!removeOldest())
        {
            file.close();
            return false;
        }
    }
    // Write file
    uint16_t totalBytes = bufferSize;
    uint16_t bytesWritten = 0;
    const uint16_t chunk = 1024;

    while (bytesWritten < totalBytes)
    {
        uint16_t toWrite = totalBytes - bytesWritten;
        if(toWrite > chunk)
        {
            toWrite = chunk;
        }
        uint16_t written = file.write(buffer + bytesWritten, toWrite);
        if (written != toWrite)
        {
            ESP_LOGD(TAG, "[SD]: Write error occurred");
            break;
        }
        bytesWritten += written;
    }

    file.close();
    //file.flush();

    if (bytesWritten != totalBytes)
    {
        ESP_LOGD(TAG, "[SD]: Failed to Stored file " + fullPath);
        return false;
    }


    return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool SD::createDirAndConnect()
{
    if(!connect()) { return false; }
    loadDirName();
    if(!createDir()) { return false; }

    return true;
}
void SD::closeDirAndDisconnect()
{
    actualFileName = 0;
    disconnect();
}

#undef TAG