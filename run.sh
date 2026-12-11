#!/bin/bash

if [[ -n "$1" ]]; then
	days=("$1")
else
	days=("01" "02" "03" "04" "05" "06" "07" "08" "09")
fi

for day in "${days[@]}"; do
	if [[ ! -d "$day" ]]; then
		echo -e "\e[31mERROR puzzle '$day' not valid\e[0m"
		continue
	fi
	if [[ ! -f "$day/Makefile" ]]; then
		echo -e "\e[31mERROR puzzle '$day' has no makefile\e[0m"
		continue
	fi
	if [[ ! -f "$day/input" ]]; then
		echo -e "\e[31mERROR puzzle '$day' has no file 'input'\e[0m"
		continue
	fi

	echo -e "\e[34mDay $day\e[0m"
	(cd "$day/" && make -s && ./a.out input && make -s clean)
done