FILE="addressbook.txt"

if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

display_records(){
    echo "Address book"
    cat "$FILE" 
}

search_records(){
    read -p "Enter the name or Id to search : " key
    result=$(grep -i "$key" "$FILE")
    if [ -n "$result" ]; then
        echo "matching records found: "
        echo "$result" | column -t -s ":"
    else 
        echo "No matching records found"
    fi
}

add_record(){
    read -p "Enter ID : " id
    if grep -q "^$id:" "$FILE"; then
        echo "Error Id already exists"
    else
        read -p "Enter name : " name
        read -p "Enter phone: " phone

        echo "$id:$name:$phone" >> "$FILE"
        echo "Record added successfully"
    fi
}
remove_record(){
    read -p "Enter the id to delete : " id
    if grep -q "^$id:" "$FILE"; then
        grep -v "^$id:" "$FILE" > temp.txt
        mv temp.txt "$FILE"
        echo "Record deleted successfully."
    else
        echo "no record found with ID : $id."
    fi
}
edit_record(){
    read -p "Enter the Id to be edited : " id
    if grep -q "^$id:" "$FILE"; then
        old_record=$(grep "^$id:" "$FILE")
        echo "Existing record: $old_record"
        read -p "Enter new name : " newName
        read -p "Enter new phone: " newPhone
        new_record="$id:$newName:$newPhone"
        grep -iv "^$old_record" "$FILE" > temp.txt
        mv temp.txt >> "$FILE"
        echo "$new_record" >> "$FILE"
        
        sort -k1 "$FILE" -o "$FILE"
        echo "record updated successfully."

    else    
        echo "no record found"
    fi
}
while true
do 
    echo "Menu"
    echo "1.Display"
    echo "2.Search"
    echo "3.Add"
    echo "4.Remove"
    echo "5.Edit"
    read choice
    case $choice in 
    1) display_records ;;
    2) search_records ;;
    3) add_record ;;
    4) remove_record
       display_records ;;
    5) edit_record ;;
esac
done