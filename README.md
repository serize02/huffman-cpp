# C++ home task \#1: Huffman encoding

Mar 15, 2025

**Problem Statement:** Write a program that performs compression using a two-pass Huffman algorithm.  

**Command Line:** The program should accept the key c for compression or d for decompression as arguments, an input file, and an output file.

```
./huffman [-v] (-c|-d) input_file output_file
```

The program should display the compression/decompression statistics: the size of the original data, the size of the resulting data, and the size that was used to store auxiliary data (for example, the table). No additional text should be in the output, only the sizes (in bytes).  

For example:

```
./huffman c myfile.txt result.bin 15678 6172 482
```


Original file size (original data): 15678 bytes, compressed data size (without any additional information): 6172 bytes, additional information size: 482 bytes. The total size of the compressed file: 6172 + 482 = 6654 bytes.  

```
./huffman result.bin myfile_new.txt 6172 15678 482
```

Decompressed file size (received data): 15678 bytes, compressed data size (without additional information): 6172 bytes, additional data size: 482 bytes. The total size of the original compressed file: 6172 + 482 = 6654 bytes.  

Please note that the displayed sizes are **NOT** the sizes of the input and output files.  

If the program is passed the `-v` key, then after outputting the compression or decompression statistics, it is necessary to output, for each symbol, the sequence of bits used for its encoding and, separated by a space, the decimal code of the symbol. The bit sequences must be sorted in lexicographical order.  

**Example.** Consider an example of compression and decompression of the file verbose_example.in from the archive with smoke tests.  

The file `verbose_example.in` contains 15 bytes: aaaaaabbbccdde� (where � corresponds to the symbol with a decimal code 255). This input file corresponds to the following Huffman tree:  

![plot](./huffman_tree.png)

Note: In general, the optimal code tree is not uniquely defined by the input: there are several equivalent optimal code trees (for example, you can invert all the bits in the Huffman codes and get optimal Huffman codes).  

Example of compression result with the -v key (with output of the sequence of bits used to encode each symbol):

```
./huffman vc verbose_example.in compressed.bin 15 5 42 0 97 100 99 101 100 1100 101 1101 255 111 98
```

Compression statistics in the first three lines: 15 bytes is the size of the uncompressed data (original file), 5 bytes is the size of the compressed data (without additional information), 42 bytes is the size of the additional data. The final size of compressed.bin: 5 \+ 42 \= 47 bytes.  

The remaining lines are binary codes corresponding to each symbol:

* `0 97` \- the symbol `a`, having decimal ASCII code 97, is encoded by a bit sequence consisting of one zero: 0.    
* `100 99` \- the symbol `c`, having decimal ASCII code 99, is encoded by the bit sequence 100.    
* `111 98` \- the symbol `b`, having decimal ASCII code 98, is encoded by the bit sequence 111.  

The string aaaaabbbccdde\\xff is encoded by the following bit stream: 000000111111110010010110111001101. This bit stream is packed into five bytes: 00000011 11111111 00100101 10111001 101 (in the last byte, only three bits are used, the remaining bits of the byte are filled with, for example, zeros).  

Example of a decompression result with the \-v key of the compressed file compressed.bin:  

```
./huffman vd compressed.bin verbose_example_new 5 15 42 0 97 100 99 101 100 1100 101 1101 255 111 98
```
Constraints: The maximum input file size is 5MB. The execution time limit is 5 seconds.  

Notes:

1. The use of standard smart pointers is not allowed in the solution for this task. We’d like to ensure you can handle the memory management properly (but you can write your own if you want).   
2. Do not output anything except the required statistics, and output the statistics exactly in the format specified in the conditions.    
3. Memory leaks are not allowed in the solution.    
4. Open files in binary mode (std::ios\_base::binary). Otherwise, the archiving result may not be portable between platforms where the line break is represented differently.    
5. If you write integer variables in binary form to a file, make sure you use a fixed-size type (for example, std::uint32\_t, but not long).    
6. Compression implies representing data in a compact form: you should not serialize the frequency table into the resulting file in text form, or write the Huffman-compressed stream in text format. However, you do not need to try to achieve maximum compression efficiency, for example, by trying to compress the frequency table when writing it to the archive.    
7. Do not store in the archive extra data that can be calculated on the existing data.   
8. Make sure that your solution is portable between platforms with different sizes of basic types. For example, if you write an integer number in binary form to a file, use a fixed-size type, for example, std::uint32\_t, but not int, long, or std::size\_t, which may have different sizes on different platforms. The little-endian/big-endian problem can be ignored.    
9. Test the solution on typical corner cases. Make sure that decompressing the compressed file results in the original file. Use the archive with tests attached to the condition. Some useful cases to check:  
   1. for an empty file;    
   2. for a file containing exactly one byte;    
   3. for a file containing a byte with code zero;    
   4. for a file containing a byte with code 255;    
   5. for a file containing exactly 256 different bytes;    
   6. for a file containing only two identical bytes;    
   7. for large text files;    
   8. for large binary files;    
   9. for large files containing random bytes and, accordingly, poorly compressible ones.    
10. In the event that the output file exists, it must be overwritten. To implement this behavior, you do not need to check for the existence of the file: overwriting the file, if it exists, is the default behavior when opening the file for writing.    
11. If you use sorting when finding Huffman codes, make sure that either you use a stable sort, or that the found codes for encoding do not change from run to run of the program due to the instability of the sort.  

Submission Format: The repository should contain the following files: `main.cpp`, `huffman.hpp`, `huffman.cpp`, and the build system files `Makefile` or `CMakeLists.txt` if you use CMake.  
