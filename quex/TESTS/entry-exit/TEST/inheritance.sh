if [[ "$1" = "--hwut-info" ]]; then
    echo "Inheritance and transitions;"
    echo "CHOICES: inheritance@start, inheritance@destination;"
    exit
fi


case $1 in 
    inheritance@start)
        ;;
    inheritance@destination)
        ;;
esac

quex -i inheritance-at-destination.qx

