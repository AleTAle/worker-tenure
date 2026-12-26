set -eu
year=$(date +%Y)
result=$(printf '2\nОрлов И. В.\nПреподаватель\n85000\n%s\nЛевина М. С.\nМетодист\n65000\n%s\n5\n' "$((year-7))" "$((year-5))" | ./worker)
test "$(printf '%s\n' "$result" | sed '1,/^Стаж строго/d')" = 'Орлов'
echo 'OK selection'
printf '0\n5\n' | ./worker | grep -Fx 'Таких работников нет.'
printf '5abc\n0\n-1\n2\n' | ./worker | grep -Fx 'Таких работников нет.'
echo 'OK invalid input recovery'
if printf '1\n' | ./worker >/dev/null 2>&1; then exit 1; fi
echo 'OK EOF'
