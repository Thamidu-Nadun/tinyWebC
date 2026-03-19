# 🚀 Web Server From Scratch

> A lightweight HTTP web server built in C from the ground up. Perfect for learning how web servers work under the hood!

## ✨ Features

- 📁 **Serve Static Files** — Effortlessly serve HTML, CSS, JavaScript, images, and more
- 🎯 **MIME Type Support** — Automatic content-type detection for proper file rendering
- ⚙️ **Custom Port Configuration** — Launch your server on any port you prefer
- 💻 **Lightweight** — Minimal dependencies, pure C implementation
- 🔧 **Easy to Use** — Simple command-line interface with intuitive options

## 🎯 What This Project Does

This is an HTTP web server implementation that demonstrates core networking concepts and server architecture. It listens for incoming HTTP requests, serves files from the `public/` directory, and responds with proper HTTP headers and MIME types.

**Perfect for:**

- Learning how HTTP servers work at the socket level
- Understanding request/response handling
- Exploring file I/O with network operations
- Building a foundation for more advanced server projects

## 🚀 Quick Start

### Prerequisites

- GCC compiler
- Linux/Unix environment (uses POSIX socket APIs)

### Building

```bash
gcc -o web_server main.c
```

### Running

```bash
# Default port (8080)
./web_server

# Custom port
./web_server -p 3000
```

Then open your browser and visit:

```
http://localhost:8080
```

## 📂 Project Structure

```
web_server/
├── main.c              # Core server implementation
├── public/             # Static files directory
│   ├── index.html      # Home page
│   ├── style.css       # Styling
│   └── script.js       # Frontend logic
└── utils/
    └── filehelper.c    # Utility functions for file handling & MIME types
```

## 🔍 How It Works

1. **Server Setup** — Binds to a socket and listens for incoming TCP connections
2. **Request Parsing** — Reads HTTP requests from clients
3. **File Serving** — Locates requested files in the `public/` directory
4. **MIME Detection** — Automatically detects file type and sets correct content-type headers
5. **Response Sending** — Sends HTTP responses with proper headers and file content

## 📝 Key Features Explained

### Auto MIME Type Detection

The server intelligently detects file types:

- `.html`, `.htm` → `text/html`
- `.css` → `text/css`
- `.js` → `application/javascript`
- `.png`, `.jpg`, `.gif` → Image types
- And many more...

### Custom Port Support

Start your server on any port with the `-p` flag:

```bash
./web_server -p 5000
```

## 🛠️ Building Blocks

- **Socket Programming** — TCP/IP communication
- **HTTP Protocol** — Request/response handling
- **File I/O** — Reading and serving file content
- **String Manipulation** — Parsing HTTP requests and building responses
- **Memory Management** — Efficient allocation and cleanup

## 💡 Learning Value

This project is an excellent resource for understanding:

- How web servers handle multiple (sequential) client requests
- HTTP protocol basics (headers, status codes, content types)
- File system operations and path handling
- Network socket programming in C
- Request routing and response generation

## 🤝 Contributing

Feel free to extend this project! Some ideas:

- Add support for multiple concurrent clients (threading)
- Implement POST request handling
- Add basic routing
- Support for CGI scripts
- Performance optimizations

## 📜 License

This project is provided as-is for educational purposes.

---

⭐ **Made with passion for learning low-level networking!**
