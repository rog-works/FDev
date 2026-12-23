#!/bin/bash

cwd=$(cd $(dirname $0); pwd)
appdir=${cwd}/../

source ${cwd}/.env.sh

domains=()
force=
verbose=
help=
for arg in "$@"; do
	if [ "${arg}" == "-f" ]; then
		force=-f
	elif [ "${arg}" == "-v" ]; then
		verbose=-v
	elif [ "${arg}" == "-h" ]; then
		help=-h
	else
		domains+=(${arg})
	fi
done

if [ ${#domains[@]} -eq 0 ]; then
	domains=("di" "mfs" "mis")
fi

if [ "${help}" == "-h" ]; then
	cat << EOS
# Usage
$ bin/script.sh [di] [mfs] [mis]
# Example
$ bin/script.sh mfs
$ bin/script.sh -f -v
$ bin/script.sh -h
EOS
else
	for domain in ${domains[@]}; do
		if [ "${domain}" == "di" ]; then
			cd ${appdir} && python script/bin/app/master/build_di.py ${force} ${verbose}
		elif [ "${domain}" == "mis" ]; then
			cd ${appdir} && python script/bin/app/master/build_mis.py ${force} ${verbose}
		else
			cd ${appdir} && vendor/bin/tranp.exe -c script/${domain}/${domain}_config.yml ${force} ${verbose}
		fi
	done
fi
