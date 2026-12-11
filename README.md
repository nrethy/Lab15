#Lab 15
## Overview
In this lab I decided to implement the chat program between 2 terminals. 
## Implmentation
In order to implement the chat feature between 2 terminals I recycled a lot of the networking code from the lab before, and decided to use forks in the clinet to make it so that I could both send and receive at the same time as the client. I came to a big issue though in implementing my server though because I could not simply fork to send out messages because they were all connected at different sockets, so I had to make use of multithreading so that I could share the memory of the users, and then use that to broadcast messages to every user.
## Screenshots
![Chat Feature functioning](img1.png)
This shows the chat feature running and sending messages between 2 clients over TCP
