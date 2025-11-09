🕵️‍♂️ Image Steganography in BMP using C
🔐 Hide secret data inside images using Least Significant Bit (LSB) encoding


📘 Project Overview

This project implements a steganography system in C that can encode (hide) and decode (extract) a secret file within a .bmp image file using the Least Significant Bit (LSB) technique.

The system ensures that:

The hidden data does not visibly alter the original image.

Only someone with the correct magic string can successfully decode the secret.

🧩 Features

✅ Encode any type of file (e.g., .txt, .c, .jpg, .pdf) inside a .bmp image
✅ Decode the secret file safely back from the image
✅ Works with standard 24-bit BMP images
✅ Input validation for file names and arguments
✅ Capacity check before encoding (ensures image is large enough)
✅ User-defined magic string protection
✅ Cross-platform compatibility (Windows/Linux)

🗂️ Project Structure
Steganography_Project/
├── main.c              # Entry point: handles encode/decode operations
├── encode.c            # Core encoding logic
├── encode.h
├── decode.c            # Core decoding logic
├── decode.h
├── types.h             # Common data types and enums
├── Makefile            # For building the project easily
└── README.md           # Project documentation

▶️ Usage
Encoding (Hiding Data)
./stego -e <source.bmp> <secret_file> [output.bmp]


Example:

./stego -e input.bmp secret.txt stego.bmp


If you omit the output filename, it defaults to stego.bmp.

You’ll be prompted to enter a magic string — this acts like a password that must be re-entered during decoding.

Decoding (Extracting Data)
./stego -d <stego.bmp> [output_filename]


Example:

./stego -d stego.bmp output


If you skip the output name, it defaults to output.

🔢 How It Works (Technical Summary)

Header Copying

The first 54 bytes of the BMP file (header) are copied unchanged.

Encoding Order

Magic string length (4 bytes)

Magic string itself

Secret file extension length (4 bytes)

Secret file extension

Secret file size (4 bytes)

Secret file data (byte-by-byte using LSBs)

Decoding Process

Reads data in the same order using reverse logic.

Confirms the magic string before reconstructing the secret file.

LSB Technique
Each byte of secret data is stored across 8 bytes of image data — replacing the least significant bit (LSB) of each image byte.

🧠 Example Run
Encoding Phase
$ ./stego -e sample.bmp message.txt hidden.bmp
Enter the magic string: Ganesh123
Header is copied...
Encoding of magic string length is done...
Encoding of magic string is done...
Encoding of secret file extension is done...
Encoding of secret file data is done...
Remaining data is copied...
Encoding is done...

Decoding Phase
$ ./stego -d hidden.bmp output
Enter the magic string: Ganesh123
Source image file is opened...
Magic string matched...
Decoded Secret file extension is .txt
Decoded secret file data is decoded...
Decoding is done...

📚 Concepts Used

File handling (fopen, fread, fwrite, fseek)

Bitwise operations for LSB manipulation

Structures for managing image and file metadata

Command-line argument parsing

Error handling and validations

🧑‍💻 Author

Ganesh A
📍 Project: Smart Image Steganography using C and BMP
🛠️ Technologies: C, Bitwise Encoding, File I/O
🎓 Built as part of academic and practical learning on information security and file encoding.

🏁 Future Enhancements

Support for PNG/JPG formats

Password-based encryption before embedding

GUI-based interface for user-friendliness

Parallel processing for faster encoding on large images

🖼️ Output Example
Stage	File	Description
Input	input.bmp	Original cover image
Hidden	secret.txt	Secret message/file
Output	stego.bmp	Image with hidden data
Decoded	output.txt	Extracted secret file