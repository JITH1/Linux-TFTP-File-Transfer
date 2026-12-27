# 📡 Linux TFTP – File Transfer Application

A command-line **File Transfer Application** implemented in C using UDP Socket Programming, based on the **Trivial File Transfer Protocol (TFTP – RFC 1350)**.

The project implements a client-server architecture supporting file uploading and downloading over a network. It demonstrates practical implementation of network communication, packet construction, acknowledgement handling, timeout mechanisms, retransmission, and concurrent client request processing.

The server uses process creation to handle multiple client requests, while separate UDP transfer sockets manage individual file transfers.

---

## 🚀 Features

- 📡 Implements TFTP based on RFC 1350.
- 📥 Supports file downloading using Read Request (RRQ).
- 📤 Supports file uploading using Write Request (WRQ).
- 🌐 Implements UDP-based client-server communication.
- 🔀 Supports concurrent client request handling using `fork()`.
- 🔌 Allocates separate transfer ports for individual clients.
- 📦 Implements TFTP packet types: RRQ, WRQ, DATA, ACK and ERROR.
- 🔢 Supports DATA packets with a maximum payload of 512 bytes.
- ✅ Implements acknowledgement verification using block numbers.
- ⏱️ Implements timeout handling using `select()`.
- 🔁 Supports packet retransmission when acknowledgements are not received.
- ⚙️ Supports OCTET and NETASCII modes where implemented.
- 🚫 Implements protocol-level error handling.
- 🧩 Uses modular programming with separate client and server directories.
- 🛠️ Uses GNU Make for independent client and server compilation.

---

## 🛠️ Technologies & Core Concepts

### Programming Language
- C Programming

### Networking Concepts
- UDP Socket Programming
- Client-Server Architecture
- TFTP Protocol – RFC 1350
- Network Addressing using IPv4
- Socket Creation and Binding
- Data Transmission using `sendto()`
- Data Reception using `recvfrom()`
- Network Byte Order Conversion
- Transfer Identifier (TID) and Transfer Port Management
- Packet Construction and Parsing
- Reliable Data Transfer over UDP

### Operating System Concepts
- Process Creation using `fork()`
- Parent and Child Process Management
- Concurrent Client Request Handling
- File Descriptor Management
- I/O Multiplexing using `select()`
- Socket Resource Management
- Process Termination and Cleanup

### File Handling
- Binary File Operations
- File Reading and Writing
- File Validation
- File Access Error Handling
- Block-Based File Transfer
- End-of-File Detection

### Development Tools
- GCC Compiler
- Linux
- GNU Make
- Git
- GitHub

---

## 📡 TFTP Protocol Overview

TFTP is a lightweight file transfer protocol that operates over UDP. It uses request and response packets to initiate and manage file transfers.

### TFTP Packet Types

| Opcode | Packet | Description |
|---|---|---|
| 1 | RRQ | Read Request – Requests a file from the server |
| 2 | WRQ | Write Request – Requests to upload a file to the server |
| 3 | DATA | Transfers file data |
| 4 | ACK | Acknowledges a received DATA packet |
| 5 | ERROR | Reports a protocol or file access error |

### DATA Packet Format

| Field | Size | Description |
|---|---:|---|
| Opcode | 2 bytes | DATA packet identifier |
| Block Number | 2 bytes | Current DATA block number |
| Data | 0–512 bytes | File payload |

### ACK Packet Format

| Field | Size | Description |
|---|---:|---|
| Opcode | 2 bytes | ACK packet identifier |
| Block Number | 2 bytes | Acknowledged DATA block |

### TFTP Error Codes

| Code | Error | Description |
|---|---|---|
| 0 | UNDEFINED_ERROR | Undefined error |
| 1 | FILE_NOT_FOUND | Requested file does not exist |
| 2 | ACCESS_VIOLATION | Access violation |
| 3 | DISK_FULL | Disk full or allocation exceeded |
| 4 | ILLEGAL_OPERATION | Illegal TFTP operation |
| 5 | UNKNOWN_TID | Unknown transfer identifier |
| 6 | FILE_EXISTS | File already exists |

---

## ⚙️ Working Methodology

The project is divided into two independent components: TFTP Client and TFTP Server.

### 1. Server Implementation

**Server Initialization**

- Create a UDP socket using `socket()`.
- Configure the server IP address and port.
- Bind the socket using `bind()`.
- Wait for incoming client requests using `recvfrom()`.

**Request Processing**

- Receive RRQ or WRQ packets.
- Extract the opcode, filename and transfer mode.
- Validate the received request.
- Identify the required file transfer operation.

**Concurrent Client Handling**

- Create a child process using `fork()`.
- Allow the parent process to continue listening for new requests.
- Handle the current file transfer in the child process.
- Allocate a separate UDP transfer socket for the request.

**RRQ – Download Operation**

- Validate the requested file.
- Open the file in binary read mode.
- Read file data in blocks of up to 512 bytes.
- Construct DATA packets with sequential block numbers.
- Send DATA packets to the client.
- Wait for the corresponding ACK.
- Handle timeout and retransmission.
- Complete the transfer after acknowledgement of the final DATA packet.

**WRQ – Upload Operation**

- Receive the client's WRQ packet.
- Extract the filename and transfer mode.
- Initialize a transfer socket.
- Open the destination file.
- Send ACK block number 0.
- Receive DATA packets from the client.
- Validate packet opcode and block number.
- Write the received payload into the destination file.
- Send an ACK for every successfully received DATA block.
- Complete the transfer after receiving the final DATA packet.

### 2. Client Implementation

**Client Initialization**

- Create a UDP socket.
- Configure server IP address and port.
- Initialize the default transfer mode.
- Maintain the client connection information.

**Command Processing**

The client supports the following commands:

| Command | Description |
|---|---|
| `connect` | Initializes communication with the server |
| `get` | Downloads a file from the server |
| `put` | Uploads a file to the server |
| `mode` | Selects the transfer mode |
| `bye` | Terminates the client |

**RRQ – Download Operation**

- Validate the requested filename.
- Construct and transmit the RRQ packet.
- Receive DATA packets.
- Verify the received block numbers.
- Write received data into the output file.
- Send ACK packets for successfully received blocks.
- Continue until the final DATA packet is received.

**WRQ – Upload Operation**

- Validate the source file.
- Construct and transmit the WRQ packet.
- Wait for ACK block number 0.
- Read the source file in blocks of up to 512 bytes.
- Construct and send DATA packets.
- Wait for the corresponding ACK.
- Verify acknowledgement block numbers.
- Continue until the final DATA packet is acknowledged.

---

## 🔑 Important Functions Implemented

### Server-Side Functions

| Function | Purpose |
|---|---|
| `initialize_server()` | Initializes the server UDP socket |
| `start_server()` | Receives and processes client requests |
| `initialize_transfer_socket()` | Creates a separate socket for file transfer |
| `check_opcode()` | Identifies the received TFTP packet type |
| `handle_RRQ()` | Processes file download requests |
| `handle_WRQ()` | Processes file upload requests |
| `send_data_packets()` | Sends file data in DATA packets |
| `send_data_with_retry()` | Handles DATA transmission and retransmission |
| `wait_for_ack()` | Waits for acknowledgement packets |
| `receive_ack()` | Receives acknowledgement packets |
| `error_func()` | Constructs TFTP ERROR packets |
| `write_data_block()` | Writes received DATA payload into a file |

### Client-Side Functions

| Function | Purpose |
|---|---|
| `initialize_client()` | Initializes the client socket |
| `process_command()` | Processes user commands |
| `client_RRQ()` | Implements the client download operation |
| `client_WRQ()` | Implements the client upload operation |
| `validate_file()` | Validates the source file |
| `write_data_block()` | Writes received DATA packets into a file |

---

## 📂 Project Structure

```text
Linux-TFTP-File-Transfer/
│
├── Client/
│   ├── main.c
│   ├── client.h
│   ├── tftp.h
│   ├── connect.c
│   ├── command.c
│   ├── client_packet.c
│   ├── client_down.c
│   └── Makefile
│
├── Server/
│   ├── main.c
│   ├── server.h
│   ├── tftp.h
│   ├── socket.c
│   ├── RRQ.c
│   ├── WRQ.c
│   └── Makefile
│
└── README.md
```

---

<img width="4460" height="2656" alt="jith1-linux-tftp-file-transfer-diagram" src="https://github.com/user-attachments/assets/cfdf6605-5ffb-4e1a-b1ed-834f9716efe5" />

---

## 💻 Compilation and Execution

### 1. Clone the Repository

```bash
git clone https://github.com/JITH1/Linux-TFTP-File-Transfer.git
cd Linux-TFTP-File-Transfer
```

### 2. Compile the Server

```bash
cd Server
make
```

### 3. Run the Server

```bash
./server
```

### 4. Compile the Client

Open another terminal:

```bash
cd Linux-TFTP-File-Transfer/Client
make
```

### 5. Run the Client

```bash
./client
```

### 6. Connect to the Server

```text
UDP Client >> connect <server_ip>
```

### 7. Download a File

```text
UDP Client >> get test.txt
```

### 8. Upload a File

```text
UDP Client >> put test.txt
```

### 9. Change Transfer Mode

```text
UDP Client >> mode octet
```

```text
UDP Client >> mode netascii
```

### 10. Exit the Client

```text
UDP Client >> bye
```

---

## 📋 Example Execution

### Server Output

```text
UDP Socket created successfully!

Server port: 6969

TFTP server is active on port : 6969

Waiting for client request...

Read request received for file test1.txt

Mode octet selected

Assigned transfer port: 20000

Sending DATA block 1

ACK block 1 received

Data transferred successfully...!
```

### Client Output – Download

```text
UDP Client >> connect 127.0.0.1

Connection initialized successfully...!

UDP Client >> get test1.txt

Read Request sent successfully...!

Receiving DATA block 1

ACK block 1 sent successfully...!

File downloaded successfully...!
```

### Client Output – Upload

```text
UDP Client >> put test2.txt

Write Request sent successfully...!

ACK block 0 received

Sending DATA block 1

ACK block 1 received

File uploaded successfully...!
```

*Note: Sample outputs are illustrative. Replace them with actual terminal output from the final implementation.*

---

## 📊 Algorithm Complexity

Let:

- `N` = Number of bytes in the file.
- `B` = Maximum DATA payload size (512 bytes).
- `P` = Number of DATA packets.

\[
P = \left\lceil \frac{N}{512} \right\rceil
\]

| Operation | Time Complexity |
|---|---|
| File Validation | O(N) |
| File Reading | O(N) |
| Packet Construction | O(1) per packet |
| Packet Parsing | O(1) per packet |
| ACK Verification | O(1) per packet |
| File Writing | O(N) |
| Complete File Transfer | O(N), excluding network delays and retransmissions |

**Auxiliary Space Complexity:** O(512) for the DATA payload buffer, excluding file I/O buffers and other protocol structures.

---

## 🧠 Technical Skills Demonstrated

### 1. C Programming and Modular Development

- Developed a modular application using separate source and header files.
- Applied structures, pointers, arrays, enumerations and function declarations.
- Implemented packet construction using memory operations such as `memcpy()`.
- Used conditional statements and loops for protocol state management.
- Applied function-based programming to separate client and server responsibilities.
- Used macros and header files to maintain common protocol definitions.

### 2. Linux System Programming

- Worked with Linux system calls and POSIX APIs.
- Implemented socket creation, binding, communication and resource cleanup.
- Used `fork()` for process creation.
- Managed parent and child process execution.
- Worked with file descriptors and process termination.
- Implemented I/O multiplexing using `select()` to monitor socket readiness.

### 3. Computer Networking and Socket Programming

- Developed UDP client-server communication.
- Used `sendto()` and `recvfrom()` for connectionless data transmission.
- Implemented IPv4 addressing using `struct sockaddr_in`.
- Applied host-to-network and network-to-host byte-order conversions.
- Designed packet structures for network communication.
- Implemented communication using server and transfer ports.
- Understood UDP characteristics such as packet loss, duplication and lack of built-in delivery guarantees.

### 4. Network Protocol Implementation

- Studied and implemented the TFTP protocol based on RFC 1350.
- Implemented RRQ and WRQ request processing.
- Designed DATA, ACK and ERROR packet structures.
- Implemented sequential block numbering.
- Validated received packet opcodes and acknowledgement numbers.
- Implemented file transfer termination using the final DATA packet.
- Worked with OCTET and NETASCII transfer modes where implemented.

### 5. Process Management and Concurrency

- Implemented concurrent client request handling using `fork()`.
- Separated the responsibilities of parent and child processes.
- Designed independent transfer handling for individual client requests.
- Managed separate transfer sockets and port allocation.
- Applied process and socket resource management.

### 6. File Handling and Data Management

- Implemented binary file reading and writing.
- Used file operations such as `fopen()`, `fread()`, `fwrite()` and `fclose()`.
- Transferred files using fixed-size data blocks.
- Implemented file validation and error checking.
- Handled end-of-file detection and final packet processing.

### 7. Reliability and Error Handling

- Implemented acknowledgement verification.
- Used timeout mechanisms to detect missing acknowledgements.
- Implemented retransmission logic for DATA packets.
- Validated packet types and block numbers.
- Worked with TFTP protocol error codes.
- Handled socket and file operation failures.

### 8. Build Automation and Version Control

- Created separate Makefiles for client and server compilation.
- Managed compilation dependencies and object files.
- Used GCC compiler warnings for debugging.
- Used Git for source-code version control.
- Managed branches, commits, merge conflicts and remote repository updates.
- Maintained the project in GitHub.

---

## 🎯 Project Objective

The primary objective of this project is to understand and implement a practical file transfer protocol using C and UDP socket programming.

The project combines Network Programming, Linux System Programming, Operating System Concepts, Process Management, File Handling and Protocol Implementation to develop a TFTP client-server application supporting file uploads and downloads.

It provides practical experience in designing network packets, managing concurrent requests, handling acknowledgements, implementing retransmission mechanisms and developing modular system-level applications.

---

## 👨‍💻 About Me

**Jithin P**

Electronics and Communication Engineering Graduate | Embedded Systems & Firmware

I am an Electronics and Communication Engineering graduate with an interest in Embedded Systems, Firmware Development, C/C++, Linux System Programming and Computer Networking.

I focus on developing strong programming fundamentals and building practical system-level applications through hands-on projects.

---

## 💻 Technical Skills

- C Programming
- C++
- Data Structures & Algorithms
- Linux System Programming
- UDP and TCP Socket Programming
- Operating System Concepts
- Process Management
- Embedded Systems
- Firmware Development
- Git and GitHub

---

## 🔗 Connect With Me

[![GitHub](https://img.shields.io/badge/-GitHub-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/JITH1)

[![LinkedIn](https://img.shields.io/badge/-LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/jithinjith)
