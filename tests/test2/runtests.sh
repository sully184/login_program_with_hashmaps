echo "Running unit tests:"

for i in tests/*_tests
do
    if test -f $i
    then 
        if $VALGRIND ./$i 2 >> tests/tests/log
        then
            echo $i PASS
        else
            echo "Error in test $i: here's tests/tests.log"
            echo "_____"
            tail tests/tests.log
            exit 1
        fi
    fi
done

./tests/test2/login_tests all_tests
echo ""
