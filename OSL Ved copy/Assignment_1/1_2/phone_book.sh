#!/bin/bash
# ------------------------------------------------------------
# 📘 Phonebook Management Script
# ------------------------------------------------------------
# Record format: FirstName<TAB>LastName<TAB>PhoneNumber
# Functions:
#   1. Add a new entry
#   2. Display all matches to a name or phone number
#   3. Sort the phonebook by last name
#   4. Delete an entry
# ------------------------------------------------------------

FILE="phonebook.txt"   # File to store the phonebook entries

# Create file if it doesn't exist
if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

# ------------------------------------------------------------
# Function 1: Add a new entry
# ------------------------------------------------------------
add_entry() {
    echo "Enter First Name: "
    read fname
    echo "Enter Last Name: "
    read lname
    echo "Enter Phone Number: "
    read phone

    # Append entry (tab-separated)
    echo -e "${fname}\t${lname}\t${phone}" >> "$FILE"  # -e backslashes la special mahnun treat karto
    echo "✅ Entry added successfully!"
}

# ------------------------------------------------------------
# Function 2: Search for a name or phone number
# ------------------------------------------------------------
search_entry() {
    echo "Enter name or phone number to search: "
    read key
    echo "-------------------------------------------"
    grep -i "$key" "$FILE"
    if [ $? -ne 0 ]; then
        echo "No matching record found."
    fi
    echo "-------------------------------------------"
}

# ------------------------------------------------------------
# Function 3: Sort by last name
# ------------------------------------------------------------
sort_phonebook() {
    echo "📂 Sorting phonebook by last name..."
    # Sort by 2nd field (last name) alphabetically
    sort -k2 "$FILE" -o "$FILE"  #k2 madhe k is key and 2 is sort by second field and -o is very very important to save the sorted output back to the same file
    echo "✅ Phonebook sorted successfully!"
}

# ------------------------------------------------------------
# Function 4: Delete an entry
# ------------------------------------------------------------
delete_entry() {
    echo "Enter First or Last Name of entry to delete: "
    read key

    # Remove lines containing the key (case-insensitive)
    grep -iv "$key" "$FILE" > temp.txt && mv temp.txt "$FILE"
    echo "🗑️ Entry deleted (if it existed)."
}

# ------------------------------------------------------------
# Main Menu Loop
# ------------------------------------------------------------
while true; do
    echo ""
    echo "=========== PHONEBOOK MENU ==========="
    echo "1. Add a New Entry"
    echo "2. Search by Name or Phone Number"
    echo "3. Sort by Last Name"
    echo "4. Delete an Entry"
    echo "5. Quit"
    echo "======================================"
    echo -n "Enter your choice [1-5]: "
    read choice

    case $choice in
        1) add_entry ;;
        2) search_entry ;;
        3) sort_phonebook ;;
        4) delete_entry ;;
        5) echo "👋 Exiting Phonebook. Goodbye!"; exit 0 ;;
        *) echo "❌ Invalid choice! Please enter 1-5." ;;
    esac
done
