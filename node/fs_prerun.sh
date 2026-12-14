#!/bin/bash

NUMBER_OF_FILES=${1:-20}
MAINDIR='./input/'

mkdir -p $MAINDIR

printf "Clearing %s\n" $MAINDIR

rm -rf $MAINDIR
mkdir $MAINDIR

printf "Number of files to create %s\n" ${NUMBER_OF_FILES}

for i in $(seq $NUMBER_OF_FILES); do 
    file="$MAINDIR$i.txt"
    touch $file
    dd if=/dev/urandom of=$file bs=1M count=200 status=none
done
