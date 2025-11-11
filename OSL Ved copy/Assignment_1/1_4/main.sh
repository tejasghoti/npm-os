#!/bin/bash
# ============================================================
# 📂 Simple File Management Program (Bash)
# Uses functions and a menu-based interface
# ============================================================

# ------------------------------
# Function: Test if file exists
# ------------------------------
test_file() {
    echo "Enter the filename to test:"
    read filename

    if [ -f "$filename" ]; then
        echo "✅ File '$filename' exists."
    else
        echo "❌ File '$filename' does NOT exist."
    fi
}

# ------------------------------
# Function: Read a file
# ------------------------------
read_file() {
    echo "Enter the filename to read:"
    read filename

    if [ -f "$filename" ]; then
        echo "📖 Contents of '$filename':"
        echo "--------------------------------------"
        cat "$filename"
        echo "--------------------------------------"
    else
        echo "⚠️ File '$filename' does not exist."
    fi
}

# ------------------------------
# Function: Delete a file
# ------------------------------
delete_file() {
    echo "Enter the filename to delete:"
    read filename

    if [ -f "$filename" ]; then
        echo "Are you sure you want to delete '$filename'? (y/n): "
        read confirm
        if [ "$confirm" = "y" ]; then
            rm "$filename"
            echo "🗑️ File '$filename' deleted successfully."
        else
            echo "❎ Deletion cancelled."
        fi
    else
        echo "⚠️ File '$filename' does not exist."
    fi
}

# ------------------------------
# Function: Display list of files
# ------------------------------
list_files() {
    echo "📂 Files in current directory:"
    echo "--------------------------------------"
    ls -1  # List files line by line
    echo "--------------------------------------"
}

# ------------------------------
# Main menu function
# ------------------------------
main_menu() {
    while true; do
        echo
        echo "========= 📁 FILE MANAGEMENT MENU ========="
        echo "1. Test if file exists"
        echo "2. Read a file"
        echo "3. Delete a file"
        echo "4. Display list of files"
        echo "5. Quit"
        echo "==========================================="
        echo -n "Enter your choice: "
        read choice

        case $choice in
            1) test_file ;;
            2) read_file ;;
            3) delete_file ;;
            4) list_files ;;
            5) echo "👋 Exiting program. Goodbye!"; exit 0 ;;
            *) echo "⚠️ Invalid choice. Please try again." ;;
        esac
    done
}

# ------------------------------
# Start the program
# ------------------------------
echo "Welcome to the File Management Program!"
main_menu
