#!/bin/bash


FILE="phonebook.txt"

if [ ! -f "$FILE" ];then
    touch "$FILE"
fi


add_entry(){

    echo "Enter First Name: "
    read fname
    echo "Enter last name: "
    read lname



    while true; do
        echo "Enter phone no:"
        read phone


        if[[ $phone =~ ^[0-9]{10}$ ]]; then
            break;
        else
            echo "Please enter 10 digit number'
            return
        fi
    done

    echo -e "${fname}\t${lname}\t{phone}" >> "$FILE"
    echo "Entry added successfully"

}

search_entry(){

    echo "Enter name or phone number: "
    read key

    grep -i "^$key" "$FILE"

    if [ $? -ne 0 ]; then
        echo "No matching record found"
    fi


    echo "----------"


}

sort_phonebook() {
    echo "Sorting phone "

    sort -k2 "$FILE" > "$FILE"
    echo "Phonebook"
}


delete_entry() {

    echo "enter first or last name"
    read name

    grep -iv "$key" "$FILE" > temp.txt && mv temp.txt "$FILE"

}
