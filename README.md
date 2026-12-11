#Lab 15
## Overview
In this lab I decided to implement the chat program between 2 terminals. 
## Implmentation
In order to implement the chat feature between 2 terminals I recycled a lot of the networking code from the lab before, and decided to use forks in the clinet to make it so that I could both send and receive at the same time as the client. I came to a big issue though in implementing my server though because I could not simply fork to send out messages because they were all connected at different sockets, so I had to make use of multithreading so that I could share the memory of the users, and then use that to broadcast messages to every user.
## Screenshots
![Chat Feature functioning](img1.png)
This shows the chat feature running and sending messages between 2 clients over TCP
## Signal Implementation 
I wanted to implement something we didn't use in another lab, so i decided to use the SIGPIPE signal, which we did not get a chance to explore. This signal will terminate the program when it attempts to write to a a pipe that is closed. This hinders our chat program as if any user decides to disconnect, this could take down the server. Therefore we make the choice to ignore the signal, and this allows for our chat program to have users both join and disconnect.
