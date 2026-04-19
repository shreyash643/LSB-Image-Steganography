#  Image Steganography using LSB in C

##  Description
This project implements image steganography using Least Significant Bit (LSB) encoding in C. It allows hiding a secret text file inside a BMP image without causing any visible distortion. The program embeds metadata such as a magic string, file extension, file size, and file content into the image bytes. The decoding process extracts the hidden data bit by bit to accurately reconstruct the original file.

---

##  Technologies Used
- C Programming
- Structures & Functions
- File Handling
- Bitwise Operations
- Command Line Arguments

---

##  How to Compile
```bash
gcc encode.c decode.c -o steg

 Usage
 Encode (Hide data)
./steg -e input.bmp secret.txt output.bmp

Decode (Extract data)
./steg -d output.bmp output.txt
