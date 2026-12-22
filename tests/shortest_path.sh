#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
program="$PWD/Danilov_laboratory"
run_dir=$(mktemp -d)
cd "$run_dir"

connect() {
    printf '13\n%s\n%s\n1000\nT%s-%s\n%s\n' "$1" "$2" "$1" "$2" "$3"
}

output=$({
    for id in 1 2 3 4 5; do
        printf '2\nKC%s\n1\n1\n1\n' "$id"
    done
    printf '7\n2\n'
    connect 1 4 10
    connect 1 3 2.25
    connect 3 4 3.5
    connect 3 4 4
    connect 3 1 1
    printf '16\n1\n4\n'
    # По очереди отправляем в ремонт обе параллельные трубы.
    printf '4\n3\n16\n1\n4\n4\n4\n16\n1\n4\n'
    printf '16\n4\n1\n16\n1\n5\n16\n5\n5\n16\n2\n4\n0\n'
} | "$program")

routes=$(printf '%s\n' "$output" | sed -n 's/.*ID конечной КС: //p; /^Длина пути: /p')
if [ "$routes" != "Кратчайший путь: 1 -> 3 -> 4
Длина пути: 5.75 км
Кратчайший путь: 1 -> 3 -> 4
Длина пути: 6.25 км
Кратчайший путь: 1 -> 4
Длина пути: 10 км
Путь не найден
Путь не найден
Кратчайший путь: 5
Длина пути: 0 км
КС не найдена" ]; then
    printf 'Ошибка поиска кратчайшего пути. Получено\n%s\n' "$routes" >&2
    exit 1
fi
printf 'Проверки кратчайшего пути прошли\n'
