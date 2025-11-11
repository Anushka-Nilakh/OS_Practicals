create() {
    echo "Enter Address book name"
    read ab
    res=$(ls | grep "^$ab$" | wc -w)
    if [ $res -gt 0 ]; then
        echo "Error: file already exists"
    else
        touch $ab
        echo "Address book '$ab' created successfully."
    fi
}

display() {
    echo "Enter Address book name"
    read ab

    if [ -f "$ab" ]; then
        echo -e "ROLLNO\tNAME\tPERCENTAGE\tBRANCH\tCLASS"
        i=1
        while IFS= read -r line
        do
            echo -e "$i\t$line"
            ((i++))
        done < "$ab"
    else
        echo "Error: File does not exist"
    fi
}

insert() {
    echo "Enter Address book name"
    read ab

    if [ -f "$ab" ]; then
        echo -ne "Enter the number of records to create: "
        read num   
        for ((i=0; i<num; i++))
        do
            echo "Enter roll number of student:"  
            read rn  
            len=$(grep -w "$rn" "$ab" | wc -l)
            if [ $len -gt 0 ]; then
                echo "Error: Roll number already exists"
            else
                echo "Enter name of student:"  
                read nm  
                echo "Enter percentage of student:"  
                read sk  
                echo "Enter Branch of student:"  
                read eg  
                echo "Enter Class of student:"  
                read hn  
                record="$rn   $nm   $sk   $eg   $hn"
                echo "$record" >> "$ab"
                echo "Record inserted successfully."
            fi
        done
    else
        echo "Error: File does not exist"
    fi
}

delete() {
    echo "Enter Address book name"
    read ab

    if [ -f "$ab" ]; then
        echo "Enter roll number to delete:"
        read rn

        # Check if record exists
        grep -w "^$rn" "$ab" > /dev/null
        if [ $? -eq 0 ]; then
            # Delete the record (match roll number exactly at the start of the line)
            grep -vw "^$rn" "$ab" > temp
            mv temp "$ab"
            echo "Record with Roll No. $rn deleted successfully."
        else
            echo "Error: Record not found."
        fi
    else
        echo "Error: File does not exist."
    fi
}



modify() {
    echo "Enter Address book name"
    read ab

    if [ -f "$ab" ]; then
        echo "Enter roll number to modify:"
        read rn

        grep -w "$rn" "$ab" > /dev/null
        if [ $? -eq 0 ]; then
            echo "Enter new name:"
            read nm
            echo "Enter new percentage:"
            read sk
            echo "Enter new branch:"
            read eg
            echo "Enter new class:"
            read hn

            newrec="$rn   $nm   $sk   $eg   $hn"
            grep -vw "$rn" "$ab" > temp
            echo "$newrec" >> temp
            mv temp "$ab"
            echo "Record updated successfully."
        else
            echo "Error: Record not found."
        fi
    else
        echo "Error: File does not exist."
    fi
}

ans=y
while [ $ans = y ]
do
    clear
    echo "*=*=*=*=* MENU *=*=*=*=*"
    echo "1) Create database"
    echo "2) View database"
    echo "3) Insert a record"
    echo "4) Delete a record"
    echo "5) Modify a record"
    echo "6) Exit"

    echo -ne "\nEnter your choice: "
    read choice

    case $choice in
        1) create ;;
        2) display ;;
        3) insert ;;
        4) delete ;;
        5) modify ;;
        6) exit ;;
        *) echo "Enter a valid choice" ;;
    esac

    echo -ne "\nDo you want to continue? (y/n): "
    read ans
done
