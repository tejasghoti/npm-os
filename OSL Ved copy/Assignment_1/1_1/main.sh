#!/bin/bash

FILE="addressbook.txt"

if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

search_entry(){
    echo "Enther the name or key:"
    read key
    echo "---------"

    grep "^$key;" "$FILE"

    if [ $? -ne 0]; then
        echo "No matching found"
    fi

    echo "---------"
}

add_entry(){
    echo "Enter the id:"
    read id

    if grep -q "^id;" "$FILE"; then
        echo "ID already existts"
        return
    fi
    echo "Enter name: "
    read name

    while true; do
        eacho "Enter 10 digit number:"
        read phone

        if [[$phone =~ ^[0-9]{10}$ ]];then
            break
        else    
            echo "Enter 10 ddgit number"
        fi
    done


    echo "$id;$name;$phone" >> "$FILE"
    echo "Enrty added succesfully
}


remove_entry(){
    echo "Enter the id of entry:"
    read id

    grep -iv "^$key;" "$FILE" > temp.txt && mv temp.txt "$FILE"

    echo "Entry removed"


}


while true; do
    echo ""
    echo "---------"
    echo "1.search"
    echo "2.add"
    echo "3.remove"
    echo "4.Quit"
    echo "-----------"
    echo -n "Enter ur choice:"
    read choice


    case $choice in
        1)search_entry ;;
        2) add_entry ;;
        3) remove_entry ;;
        4) echo "Exit ing"; exit 0 ;;
        *) invalid choice Please enter ;;
    esac

done