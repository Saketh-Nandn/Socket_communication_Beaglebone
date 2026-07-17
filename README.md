# TCP Socket Programming — BeagleBone Black (C Server) + Java Client

A client-server application built during my internship at **Electronics Corporation of India Limited (ECIL)**, where I worked on communication systems supporting defense applications. This repo shows the core networking logic — a C server running on a BeagleBone Black talking to a Java client over TCP/IP.

![System architecture](images/socket-architecture.svg)

## Background — Where This Came From

At ECIL, I was the sole software developer on a Software-Defined Radio (SDR) project for defense communication applications. The real system used this exact client-server architecture — a BeagleBone Black running a C server, communicating over a TCP/IP socket connection with a Java client running on a regular computer — to transmit **live audio data** between two devices in real time.

The audio side of that project was tightly coupled to specific hardware (microphone input, audio codecs, buffering for real-time playback) and isn't something that makes sense to reproduce generically here. What I've rebuilt in this repo instead is the **core socket programming logic** that made the whole thing possible — the actual TCP connection, the server listening and accepting a client, and both sides reliably sending and receiving data back and forth. That networking foundation is exactly what the audio streaming was built on top of; I've just kept the payload as simple text messages instead of audio bytes so the underlying mechanics are clear and easy to run on any machine.

## What This Project Actually Does

- The **server** (written in C) runs on the BeagleBone Black. It opens a TCP socket, binds it to a port, and waits for a client to connect.
- The **client** (written in Java) runs on a regular computer. It connects to the BeagleBone Black's IP address on that same port.
- Once connected, the two sides just take turns — the client sends a message, the server prints it and sends a reply, and this goes back and forth until either side types `exit`.

It's intentionally simple on the surface, but it demonstrates the real fundamentals: opening a socket, handling a connection, and reliably exchanging data between two completely different machines and two completely different programming languages, over a real network.

## How It Works

**On the BeagleBone Black (server, written in C):**
1. Create a TCP socket
2. Bind it to a port (5000 in this code)
3. Listen for an incoming connection
4. Accept a client when one connects
5. Loop: receive a message, print it, type a reply, send it back

**On the computer (client, written in Java):**
1. Open a socket connection to the BeagleBone Black's IP address and port
2. Loop: type a message and send it, then wait for and print the server's reply

Since the server and client are written in two different languages running on two completely different systems, the thing that actually makes it all work is that both sides agree on the same protocol underneath: TCP/IP. Neither side needs to know or care what language the other side is written in — sockets just deal in raw bytes over the network.

![Example console output](images/sample-output.svg)
<!-- This is a mocked-up example of what the output looks like, since I don't have the original terminal screenshots anymore. Swap in your own real screenshots here if you rebuild and run this yourself. -->

## How to Run It

**1. On the BeagleBone Black (or any Linux machine), compile and run the server:**
```bash
gcc server.c -o server
./server
```
It'll print a message and wait for a client to connect.

**2. Find the BeagleBone Black's IP address** (run this on the BeagleBone Black itself):
```bash
hostname -I
```

**3. On your computer, compile and run the Java client**, passing in that IP address:
```bash
javac Client.java
java Client 192.168.1.50
```
(replace `192.168.1.50` with whatever IP address you found in step 2)

**4. Start typing messages** in either terminal — whatever you type on the client side shows up on the server side, and whatever the server replies with shows up back on the client. Type `exit` on either side to end the conversation cleanly.

Both machines need to be on the same network for this to work, since we're connecting directly by IP address rather than going through the internet.

## What I Learned

This project was where socket programming really clicked for me — understanding that a "connection" between two devices is really just an agreed-upon sequence of system calls (`socket`, `bind`, `listen`, `accept` on the server side; `connect` on the client side) that both operating systems handle for you underneath. It also drove home how language doesn't matter at the network layer — a C program on an embedded Linux board and a Java program on a laptop can talk to each other perfectly fine, because TCP/IP doesn't care what language wrote the bytes, only that both sides agree on how to interpret them.

Working on the real version of this at ECIL — where those same bytes carried live audio instead of text — also taught me a lot about the difference between "make two things talk to each other" and "make two things talk to each other reliably, in real time, in a system where failure isn't an option." That distinction mattered a lot in a defense communication context, and it's a mindset I've carried into every networked system I've worked on since.

## Files

- `server.c` — the C server, meant to run on the BeagleBone Black (or any Linux system)
- `Client.java` — the Java client, meant to run on a regular computer
- `images/socket-architecture.svg` — diagram of how the two sides connect
- `images/sample-output.svg` — illustrative example of what running both sides looks like in the terminal
