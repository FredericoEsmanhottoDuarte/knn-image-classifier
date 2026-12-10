Autorship:
Frederico Esmanhotto Duarte (20250459)

Files:

arguments.h/arguments.c - argument parsing, filling a structure with the necessary information for the program operation;

classification.h/classification.c - de facto classification of the images, calculation of the distance between a test image and a training image, insertion of the closest images into a struct and classification of them, using detailed mode if so asked;

normalization.h/normalization.c - normalization functions for z-score and min-max, operating in the structures that store the images;

read_file.h/read_file.c - structures for storing the images as they are in the histogram file, includes functions for reading the histogram file;

main.c - final implementation of the assignment with int run as a subfunction of int main for error management;

Makefile - simple makefile;

Compilation:

use make tudo for compiling, make faxina for cleaning;

Organization:

The main idea of the project was to try to store each histogram into a struct containing the necessary information so the functions of classification could easily operate on them, while also having an additional struct made so to store the closest images after calculating the distance.
As such everything comes down to operating on two major image_histogram_vector test and training.

The insertion of an image in the closest training images vector is done by comparing if the latest image in the vector is larger than the distance from the new image and so on subsequently.

The count of classes is done by comparing each name with each other name in the distance_node vector.

Bugs:

-k 1junk is accepted as 1;
