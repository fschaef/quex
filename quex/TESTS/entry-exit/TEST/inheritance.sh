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
        rm -f ./inheritance-lexer
        quex -i inheritance-at-start.qx -o Lexer --cbm --language C
        gcc inheritance-lexer.c -I. -o inheritance-lexer Lexer/Lexer.c -DQUEX_OPTION_ASSERTS
        ./inheritance-lexer

        echo
        echo "-- RULE: derived mode does not inherit 'entry from X' from base mode."
        quex -i inheritance-at-start2.qx -o Lexer --cbm --language C
        gcc inheritance-lexer.c -I. -o inheritance-lexer Lexer/Lexer.c -DQUEX_OPTION_ASSERTS
        ;;
esac


