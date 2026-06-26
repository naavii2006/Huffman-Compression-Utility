# Huffman Compression Utility

A high-performance, lossless file compression engine engineered in C++, implementing the Huffman coding algorithm to achieve efficient data reduction.

## Technical Overview
* **Algorithm**: Utilizes the greedy Huffman coding approach to generate optimal variable-length codes based on character frequency analysis.
* **Data Structures**: Implements a custom Min-Binary Heap to manage frequency nodes and construct the Huffman Tree efficiently.
* **Complexity**: Achieves $O(N \log N)$ time complexity for tree construction and encoding.
* **Optimization**: Employs bit-level manipulation to convert character streams into compact binary output.

## Key Features
* **Lossless Compression**: Ensures 100% data integrity during the transformation between plain text and compressed binary formats.
* **Modular Design**: Decouples frequency analysis, tree construction, and file I/O for high maintainability.
* **Robust Testing**: Includes a validation suite covering edge cases such as empty files and single-character sequences.

## Getting Started
### Prerequisites
* A C++ compiler (e.g., `g++` with C++17 support or higher).

### Building and Running
```bash
# Compile the engine
g++ -O3 src/main.cpp -o huffman

# Run against a test file
./huffman tests/sample.txt