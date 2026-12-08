#pragma once
#include  <cstdint>
#include <string>

class DirName
{
    private:
        uint16_t year;
        uint16_t month;
        uint16_t day;
        uint16_t offset;

        void parse(const char*);
    public:
        DirName();
        DirName(const std::string&);
        DirName(const char*);


        friend bool operator< (const DirName& l, const DirName& r);
        friend bool operator> (const DirName& l, const DirName& r);
        friend bool operator==(const DirName& l, const DirName& r);
        friend bool operator!=(const DirName& l, const DirName& r);

        DirName& operator+=(int);
        DirName& operator++();
        DirName operator++(int);

        DirName& operator=(const char*);
        DirName& operator=(const std::string&);
        DirName& operator=(const uint8_t);

        const char* toChar(char*);
        std::string toString();
        uint8_t toUint();
};