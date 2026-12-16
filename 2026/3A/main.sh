#!/bin/zsh

if [ "$#" != 1 ]
then
	echo "Expects one command line argument of input file."
	exit 1
fi

file_path=$1

if [ -f $file_path ]
then
	echo "The file exists!"
else
	echo "The file does not exist :("
fi

