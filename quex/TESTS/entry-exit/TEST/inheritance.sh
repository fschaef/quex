if [[ "$1" = "--hwut-info" ]]; then
    echo "Inheritance and transitions;"
    echo "CHOICES: @start, @destination;"
    exit
fi


case $1 in 
    @start)
        echo "RULE: \"``BASE : <exit: X>`` permits ``DERIVED`` to exit towards ``X``.\""
        echo "RULE: \"``X : <entry: BASE>`` permits ``X`` to be entered from ``DERIVED``.\""
        echo
        rm -f ./inheritance-lexer
        quex -i inheritance/at_start.qx --language C
        gcc inheritance-lexer.c -I. -o inheritance-lexer Lexer/Lexer.c -DQUEX_OPTION_ASSERTS -ggdb
        ./inheritance-lexer
        ;;
    @destination)
        echo "RULE: ``X : <exit: BASE>`` does not permit ``X`` to exit towards ``DERIVED``."
        rm -f ./inheritance-lexer
        quex -i inheritance/at_destination_0.qx -o Lexer --cbm --language C
        gcc inheritance-lexer.c -I. -o inheritance-lexer Lexer/Lexer.c -DQUEX_OPTION_ASSERTS
        ./inheritance-lexer

        echo
        echo "RULE:  ``BASE : <entry: X>`` does not permit ``DERIVED`` to be entered from ``X``."
        echo
        quex -i inheritance/at_destination_1.qx -o Lexer --cbm --language C
        gcc inheritance-lexer.c -I. -o inheritance-lexer Lexer/Lexer.c -DQUEX_OPTION_ASSERTS
        ;;
esac

rm -rf inheritance-lexer
