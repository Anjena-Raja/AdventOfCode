#!/bin/zsh

function num_additional_squares
{
	local row=$1
	local col=$2
	local num_squares=0
	local stop_len=$(( row < col ? row : col ))

	for i in $(seq 1 $stop_len)
	do
		local top_row=$(( row - i ))
		local lower_left=${${trees_mat[$row]}[$col - $i]}
		local upper_left=${${trees_mat[$top_row]}[$col - $i]}
		local upper_right=${${trees_mat[$top_row]}[$col]}
		if [[ $lower_left = "#" && $upper_left = "#" && $upper_right = "#" ]]
		then
			(( num_squares++ ))
		fi
	done

	echo $num_squares
}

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
			(( squares+=$(num_additional_squares $row $col) ))
		fi
	done
done

echo "$squares"

