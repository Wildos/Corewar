# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    compilo_test.sh                                    :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2018/09/04 13:31:27 by tfernand          #+#    #+#              #
#    Updated: 2018/10/17 14:39:22 by tfernand         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#!/bin/zsh
pth="files_to_compile/"
file=""

if [ $# -eq 1 ]; then
	../asm $pth"zork.s"
else
	for entry in $pth/*
	do
		dif=""
		if [ "${entry##*.}" = "s" ]; then
			file=`basename $entry .s`
			../../Corewar_data/asm $pth$file".s"
			mv $pth$file".cor" $pth$file".cor.sv"
			../asm $pth$file".s"
			diff $pth$file".cor.sv" $pth$file".cor" > /dev/null
			if [ $? -ne 0 ]; then
				echo "\033[0;31mError with "$pth$file".s";
				hexdump $pth$file".cor.sv" > ori.tst
				hexdump $pth$file".cor" > our.tst
			#diff ori.tst our.tst
			else
				echo "\033[0;32m"$pth$file".s is Ok"
			fi	
			echo "\033[m"
		fi
	done
fi
