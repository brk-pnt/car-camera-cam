#! /bin/bash

if [ -z "$1" ]; then
    echo "Missing lib name"
    exit 1
fi

cd lib

mkdir -p {"$1","$1"/include/"$1","$1"/src}
touch {"$1"/include/"$1"/"$1".hpp,"$1"/src/"$1".cpp}
touch "$1"/library.json

cd ..

exit 0