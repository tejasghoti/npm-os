#!/bin/bash
# ------------------------------------------------------------
# 📘 Address Book Management Script
# ------------------------------------------------------------
# This script maintains an address book (address.txt)
# Each record format: ID;Name;Phone
# It provides options to:
#   1. Search an entry
#   2. Add a new entry
#   3. Remove an entry
#   4. Quit
# ------------------------------------------------------------

FILE="address.txt"   # File where address book entries are stored

# Create the file if it does not exist
if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

# ---------------------------
# Function to search an entry
# ---------------------------
search_entry() {
    echo "Enter name or ID to search: "
    read key
    echo "--------------------------------------"
    # grep searches for lines matching the key
    # grep -i "$key" "$FILE"
    grep "^$key;" "$FILE"

    # $? stores exit code of last command
    if [ $? -ne 0 ]; then
        echo "No matching record found."
    fi
    echo "--------------------------------------"
}

# ---------------------------
# Function to add a new entry
# ---------------------------
add_entry() {
    echo "Enter ID: "
    read id

    # check duplicate id
    if grep -q "^$id;" "$FILE"; then
        echo "❌ ID already exists! Duplicate IDs not allowed."
        return
    fi

    echo "Enter Name: "
    read name

    # validate phone number
    while true; do
        echo "Enter 10 digit Phone Number: "
        read phone

        if [[ $phone =~ ^[0-9]{10}$ ]]; then
            break
        else
            echo "❌ Invalid Phone Number! Must be exactly 10 digits."
        fi
    done

    echo "$id;$name;$phone" >> "$FILE"
    echo "✅ Entry added successfully!"
}

# add_entry() {
#     echo "Enter ID: "
#     read id
#     echo "Enter Name: "
#     read name

#     while true; do
#         echo "Enter 10 digit Phone Number: "
#         read phone

#         if [[ $phone =~ ^[0-9]{10}$ ]]; then
#             break
#         else
#             echo "❌ Invalid Phone Number! Must be exactly 10 digits."
#         fi
#     done

#     echo "$id;$name;$phone" >> "$FILE"
#     echo "✅ Entry added successfully!"
# }

# ------------------------------
# Function to remove an entry
# ------------------------------
remove_entry() {
    echo "Enter ID or Name of entry to remove: "
    read key

    # Use grep -v to exclude the line(s) containing key
    # grep -iv "$key" "$FILE" > temp.txt && mv temp.txt "$FILE"
  grep -iv "^$key;" "$FILE" > temp.txt && mv temp.txt "$FILE"
    echo "🗑️ Entry removed (if it existed)."
}

# ---------------------------
# Main Menu Loop
# ---------------------------
while true; do
    echo ""
    echo "========== ADDRESS BOOK =========="
    echo "1. Search Address Book"
    echo "2. Add an Address Entry"
    echo "3. Remove an Address Entry"
    echo "4. Quit"
    echo "=================================="
    echo -n "Enter your choice [1-4]: "
    read choice

    case $choice in
        1) search_entry ;;
        2) add_entry ;;
        3) remove_entry ;;
        4) echo "👋 Exiting Address Book. Goodbye!"; exit 0 ;;
        *) echo "❌ Invalid choice! Please enter 1-4." ;;
    esac
done



# #!/bin/bash

# file="address_book.txt"
# touch "$file"

# while true
# do
#     echo "----ADDRESS MENU----"
#     echo "1. Create new address book"
#     echo "2. Insert new record"
#     echo "3. Delete a record"
#     echo "4. Modify a record"
#     echo "5. View all records"
#     echo "6. Exit"

#     read -p "Enter your choice: " ch

#     case $ch in
#         1)
#             > "$file"
#             echo "New address book created."
#             ;;
#         2)
#             read -p "Enter name: " name
#             read -p "Enter email: " mail
#             read -p "Enter number: " number
#             echo "$name|$mail|$number" >> "$file"
#             echo "Record added successfully."
#             ;;
#         3)
#             read -p "Enter name to be deleted: " name
#             grep -v "^$name|" "$file" > temp.txt && mv temp.txt "$file"
#             echo "Record deleted successfully."
#             ;;
#         4)
#             read -p "Enter name to be modified: " name
#             grep -v "^$name|" "$file" > temp.txt && mv temp.txt "$file"
#             read -p "Enter new name: " nname
#             read -p "Enter new email: " nemail
#             read -p "Enter new number: " nnumber
#             echo "$nname|$nemail|$nnumber" >> "$file"
#             echo "Record modified successfully."
#             ;;
#         5)
#             if [ -s "$file" ]; then
#                 echo "----ADDRESS BOOK----"
#                 column -t -s "|" "$file"
#             else
#                 echo "Address book is empty."
#             fi
#             ;;
#         6)
#             echo "Exiting program."
#             exit 0
#             ;;
#         *)
#             echo "Invalid choice. Try again."
#             ;;
#     esac
#     echo
# done
