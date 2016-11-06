# Nonogram reader

This is a small C++ program that is able to read in and display a playing field 
for [nonograms](https://en.wikipedia.org/wiki/Nonogram). It shows the hint 
related to each row and column. Only binary nonograms are supported.

This is supposed to have manual gameplay and an automatic solver in it, but it 
does not.

## Usage

First, compile the program using `make`. Then run `./main`. This starts an 
interactive menu where you can input the height and the width, then the pixels 
as zeros and ones. Another option is to read from an input stream such as 
a file: `cat file.txt | ./main`.

## License

The program is licensed under the MIT License.
