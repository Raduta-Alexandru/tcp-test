# Usage

## Building

To run the experiment, build the client and server with `make` and run them in two different terminals.

## Prerequizites
The server and the client are using ports 10001 and 10002 of loopback for communication, so they need to be free. 

## Running

The server need to be running before the client.

To watch the communication between them, run `sudo tcpdump -tt -i lo dst port 10001 | python3 analize_time.py` in a third terminal.

To start the test with the server running `recv()` from the start, run `./server`, and if you want for it to wait for user input, run `./server 0`.
