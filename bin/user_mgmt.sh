#!/bin/bash

# Prompt for group name and check for duplicates
while true; do
    read -p "Enter new group name: " groupname
    if getent group "$groupname" > /dev/null; then
        echo "Group '$groupname' already exists. Try another name."
    else
        break
    fi
done

# Create the group
groupadd "$groupname"

# Prompt for username and check for duplicates
while true; do
    read -p "Enter new username: " username
    if getent passwd "$username" > /dev/null; then
        echo "User '$username' already exists. Try another name."
    else
        break
    fi
done

# Create the user with bash shell and add to group
useradd -m -s /bin/bash -g "$groupname" "$username"

# Set password for the user
passwd "$username"

# Ensure user is in the group (redundant if -g used, but for safety)
usermod -aG "$groupname" "$username"

# Create directory at root with username
dir="/$username"
mkdir -p "$dir"

# Set ownership to user and group
chown "$username:$groupname" "$dir"

# Set permissions: full control for owner and group, sticky bit for delete protection
chmod 770 "$dir"
chmod +t "$dir"

echo "User, group, and directory setup complete."
