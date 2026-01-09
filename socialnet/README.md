SocialNet simulator-long assignment 2

author: Dravya Mehta

2024EE11099





### Available commands:



ADD\_USER <username>:



&nbsp;	Adds a user to SocialNet



&nbsp;	Usernames are case-sensitive



&nbsp;	Handles duplicate entries with appropriate error messages



ADD\_FRIEND <name1> <name2>:



&nbsp;	Creates a mutual friendship between name1 and name2



&nbsp;	Handles self-friendship attempts (name1 = name2)



&nbsp;	checks existence of both users



&nbsp;	Prevents duplicate friendships



ADD\_POST <username> "<content>":



&nbsp;	Creates a post for the specified user



&nbsp;	Content must be enclosed in double quotes, anything between the first '"' and the last '"' is considered as the intended post.



&nbsp;	checks user existence before posting



&nbsp;	Posts are automatically timestamped and stored in a chronological order



LIST\_FRIENDS <username>:

&nbsp;	Displays all friends of the specified user in alphabetical order



&nbsp;	Shows appropriate message if user has no friends



&nbsp;	Validates user existence



SUGGEST\_FRIENDS <username> <N>:' 



&nbsp;	Suggests top N potential friends based on mutual friend count



&nbsp;	Results are sorted by number of mutual friends (descending) and then alphabetically



&nbsp;	Handles edge cases like N<=0 or user not existing



DEGREES\_OF\_SEPARATION <user1> <user2>:



&nbsp;	Calculates the minimum number of friendship connections between two users



&nbsp;	Returns the degree count or -1 if no path exists/either users dont exist 



&nbsp;	Handles same user (returns 0) and validates user existence(returns -1 if either users dont exist)



OUTPUT\_POSTS <username> <N>:



&nbsp;	Displays the N most recent posts by the user



&nbsp;	Shows posts in reverse chronological order (newest first)



&nbsp;	Validates user existence



END\_SOCIALNET:



&nbsp;	Terminates the SocialNet simulator



No additional parameters accepted, strictly accepts the specified format and flags any deviations from this format





### Usage Instructions:



Before running, change the directory to the folder containing the source files.



For Windows Command Prompt:

&nbsp;   Compilation:

&nbsp;       g++ SocialNet.cpp -o SocialNet\_exec

&nbsp;   Execution:

&nbsp;       ./SocialNet\_exec



For Bash / Git Bash:

&nbsp;   Compilation:

&nbsp;       chmod +x compile.sh

&nbsp;   Execution:

&nbsp;       ./compile.sh



