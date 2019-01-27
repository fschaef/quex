if [[ "$1" = "--hwut-info" ]]; then
    echo "Inheritance and transitions;"
    echo "CHOICES: @start, @destination;"
    exit
fi


case $1 in 
    @start)
        quex -i inheritance-at-start.qx
        quex -i inheritance-at-start2.qx
        ;;
    @destination)
        quex -i inheritance-at-destination.qx
        ;;
esac


