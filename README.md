# LSB Image Steganography using C

A simple and efficient **Image Steganography** project implemented in **C programming** using the **Least Significant Bit (LSB)** technique.
This project hides secret text/files inside a `.bmp` image without visibly changing the image appearance.

---

# 📌 Project Overview

Steganography is the technique of hiding secret information inside another file such as an image, audio, or video.

In this project:

* A secret file (`.txt`, `.c`, `.h`, `.sh`) is hidden inside a BMP image.
* The encoding is done by modifying the **Least Significant Bit (LSB)** of image pixels.
* The hidden data can later be extracted using the decoding process.

---

# 🛠 Technologies Used

* **Language:** C
* **Concepts Used:**

  * File Handling
  * Bit Manipulation
  * Structures
  * Command Line Arguments
  * BMP Image Processing
  * LSB Encoding & Decoding

---

# 📂 Project Structure

```text
.
├── encode.c          # Encoding functions
├── encode.h
├── decode.c          # Decoding functions
├── decode.h
├── common.h          # Common macros
├── types.h           # User-defined data types
├── test_encode.c     # Main driver file
├── beautiful.bmp     # Input BMP image
├── secret.txt        # Secret file to hide
└── output.bmp        # Generated stego image
```

---

# 🔍 Working Principle

## Encoding

1. Open source BMP image.
2. Open secret file.
3. Copy BMP header directly.
4. Encode:

   * Magic string
   * File extension
   * Secret file size
   * Secret file data
5. Store encoded data inside image LSB bits.
6. Generate stego image.

---

## Decoding

1. Open stego image.
2. Skip BMP header.
3. Decode:

   * Magic string
   * File extension
   * Secret file size
   * Secret file content
4. Recreate original secret file.

---

# 🧠 LSB Technique

In LSB steganography, only the **last bit** of image bytes is modified.

Example:

```text
Original byte : 10110110
Secret bit    :        1
Modified byte : 10110111
```

Since only 1 bit changes, the image looks visually unchanged.

---

# ⚙️ Compilation

Compile using GCC:

```bash
gcc test_encode.c encode.c decode.c -o a.out
```

---

# 🚀 Encoding Command

```bash
./a.out -e beautiful.bmp secret.txt output.bmp
```

### Parameters

| Argument        | Description        |
| --------------- | ------------------ |
| `-e`            | Encode mode        |
| `beautiful.bmp` | Source image       |
| `secret.txt`    | Secret file        |
| `output.bmp`    | Output stego image |

---

# 🔓 Decoding Command

```bash
./a.out -d output.bmp decoded
```

### Parameters

| Argument     | Description      |
| ------------ | ---------------- |
| `-d`         | Decode mode      |
| `output.bmp` | Stego image      |
| `decoded`    | Output file name |

---

# 📸 Example

## Before Encoding

* Image: `beautiful.bmp`
* Secret File: `secret.txt`

## After Encoding

* Generated Image: `output.bmp`

The image appears identical, but contains hidden data.

---

# ✨ Features

* Hides secret files inside BMP images
* Supports:

  * `.txt`
  * `.c`
  * `.h`
  * `.sh`
* Magic string verification
* File size encoding
* File extension encoding
* Command-line interface
* Simple and lightweight implementation

---

# 📚 Important Concepts Implemented

* BMP Header Handling
* File Pointer Operations
* Bitwise Operators
* LSB Manipulation
* Data Encoding/Decoding
* Dynamic File Validation

---

# 🔐 Security Note

This project provides **basic steganography**, not encryption.
Anyone aware of the decoding mechanism can extract the hidden data.

For better security:

* Combine with encryption (AES/DES)
* Use password protection
* Randomize encoding locations

---

# 🎯 Learning Outcomes

Through this project, you can learn:

* Real-time file handling in C
* Image processing basics
* Bit-level programming
* Steganography concepts
* Memory-efficient embedded-style programming

---

# 👨‍💻 Author

**Blesswin E Vinoy**

Electronics and Communication Engineering

---

# 📌 Future Improvements

* Support PNG/JPEG images
* Add encryption
* GUI interface
* Password-based decoding
* Audio/Video steganography support
