#!/bin/zsh

if [ "$#" != 1 ]
then
	echo "Expects one command line argument of input file."
	exit 1
fi

file_path=$1

if [ ! -f $file_path ]
then
	exit 2
fi

n=$(wc -l < $file_path)
trees_mat=()
squares=0

for row in $(seq 1 $n)
do
	line=$(head -n $row $file_path | tail -1)
	trees_mat+=$line
	for col in $(seq 1 ${#line})
	do
		if [ ${line[$col]} = "#" ]
		then
			#check if valid square and increment if so
		fi
	done
done

echo "$squares"
		
