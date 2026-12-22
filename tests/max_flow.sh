#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
program="$PWD/Danilov_laboratory"
run_dir=$(mktemp -d)
cd "$run_dir"

connect() {
    printf '13\n%s\n%s\n1000\nT%s-%s\n10\n' "$1" "$2" "$1" "$2"
}

# Каждая труба пропускает 10000. После пути 1-2-3-8 нужен обратный переход 3-2.
output=$({
    for id in 1 2 3 4 5 6 7 8 9; do
        printf '2\nKC%s\n1\n1\n1\n' "$id"
    done
    connect 1 2
    connect 2 3
    connect 3 8
    connect 1 4
    connect 4 5
    connect 5 3
    connect 2 6
    connect 6 9
    connect 9 8
    printf '7\n7\n15\n1\n8\n15\n8\n1\n'
    # Параллельные трубы, затем ремонт одной из них.
    connect 1 8
    connect 1 8
    printf '15\n1\n8\n4\n10\n15\n1\n8\n0\n'
} | "$program")

flows=$(printf '%s\n' "$output" | sed -n 's/.*Максимальный поток: \([0-9]*\).*/\1/p')
if [ "$flows" != "20000
0
40000
30000" ]; then
    printf 'Ошибка расчёта потока. Получено\n%s\n' "$flows" >&2
    exit 1
fi
printf 'Проверки максимального потока прошли\n'
