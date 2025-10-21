#!/bin/bash
TESTNUMBER=1

function printresult {
    if [[ $1 -eq 0 ]] 
    then
        echo Result: SUCCESS
    elif [[ $1 -eq 1 ]]
    then
        echo Result: FAIL
        exit 1
    elif [[ $1 -eq 2 ]]
    then
        echo Result: something went wrong...
        exit 2
    fi

    echo -e
}

function output_test {
    echo "Output test: $1"
    grep $1 > res_grep
    ../s21_grep $1 > res_s21_grep
    diff res_grep res_s21_grep > /dev/null
    printresult $?
}

# Без флагов
output_test "\"\" ../s21_grep.c"
output_test "int ../s21_grep.c"
output_test "blabla ../s21_grep.c"
output_test "int ../s21_grep.c notexistfile testfile"

# Одиночные опции
output_test "-e int -e pattern ../s21_grep.c"
output_test "-e int -e blabla ../s21_grep.c"
output_test "-e int -e blabla ../s21_grep.c testfile"
output_test "-e - ../s21_grep.c testfile"
output_test "-i iNT ../s21_grep.c"
output_test "-i iNT ../s21_grep.c testfile notexistfile"
output_test "-v int ../s21_grep.c"
output_test "-v \"\" ../s21_grep.c"
output_test "-v int ../s21_grep.c testfile"
output_test "-c int ../s21_grep.c"
output_test "-c \"\" ../s21_grep.c"
output_test "-c int ../s21_grep.c testfile"
output_test "-c aaa ../s21_grep.c testfile"
output_test "-l int ../s21_grep.c testfile"
output_test "-l cats ../s21_grep.c testfile"
output_test "-l kkk ../s21_grep.c testfile"
output_test "-n int ../s21_grep.c"
output_test "-n int ../s21_grep.c testfile"
output_test "-n cats ../s21_grep.c testfile"
output_test "-n aaa ../s21_grep.c testfile"
output_test "-h int ../s21_grep.c"
output_test "-h int ../s21_grep.c testfile"
output_test "-h cats ../s21_grep.c testfile"
output_test "-h aaa ../s21_grep.c testfile"
output_test "-s pattern ../s21_grep.c sadasd"
output_test "-f pattern_test_file1 ../s21_grep.c"
output_test "-f pattern_test_file1 ../s21_grep.c testfile"
output_test "-f pattern_test_file2 ../s21_grep.c testfile jskal"
output_test "-o cats ../s21_grep.c"
output_test "-o cats testfile"
output_test "-o pattern ../s21_grep.c testfile"
output_test "-o \"\" ../s21_grep.c testfile"

# Комбинции
output_test "-ic InT ../s21_grep.c"
output_test "-iv InT ../s21_grep.c"
output_test "-ic cAts ../s21_grep.c testfile"
output_test "-ihc cAts ../s21_grep.c testfile"
output_test "-vn int ../s21_grep.c"
output_test "-no int ../s21_grep.c"
output_test "-no int ../s21_grep.c testfile"
output_test "-nf -pattern_test_file1 ../s21_grep.c testfile"
output_test "-ih PaTteRn ../s21_grep.c testfile"
output_test "-f -pattern_test_file1 -e config ../s21_grep.c testfile"
output_test "-f pattern_test_file1 -e config ../s21_grep.c testfile"
output_test "-f -pattern_test_file1 -f pattern_test_file1 -e config ../s21_grep.c testfile"

rm res*