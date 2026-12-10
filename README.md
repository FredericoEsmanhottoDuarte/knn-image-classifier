Autorship:
Frederico Esmanhotto Duarte (20250459)

Files:

arguments.h/arguments.c - argument parsing, filling a structure with the necessary information for the program operation;

classification.h/classification.c - de facto classification of the images, calculation of the distance between a test image and a training image, insertion of the closest images into a struct and classification of them, using detailed mode if so asked;

confusao.h/confusao.c - tracks the classes and builds, updates, prints and frees the confusion matrix.

normalization.h/normalization.c - normalization functions for z-score and min-max, operating in the structures that store the images;

read_file.h/read_file.c - structures for storing the images as they are in the histogram file, includes functions for reading the histogram file;

main.c - final implementation of the assignment with int run as a subfunction of int main for error management;

Makefile - simple makefile;

Compilation:

From the repository root, run `make -C src tudo` to build `bin/knn`
and `make -C src faxina` to remove generated files.

Usage

    ./bin/knn -t train.txt -v test.txt -k K [-n min-max|z-score] [-d] [-c]

The program always reports accuracy. Use `-d` to show the result for
each test image and `-c` to print the confusion matrix before accuracy.
You can use both flags together.

Detailed mode (`-d`)

    ./bin/knn -t train.txt -v test.txt -k 3 -d

Detailed mode prints one line per test image. The actual class comes from
the filename. For example, the actual class of `cat_1.pgm` is `cat`.
`correta` means the predicted class matched the actual class.
`incorreta` means the prediction differed.

    cat_1.pgm: correta
    dog_2.pgm: incorreta
    Acuracia = 50.0%

When both `-d` and `-c` are enabled, the per-image results come first,
followed by the confusion matrix and then the overall accuracy.

Confusion matrix (`-c`)

The matrix counts each test image once. Rows are actual classes and
columns are predicted classes. Diagonal cells count correct predictions,
and off-diagonal cells count misclassifications. The numbers above the
columns correspond to the class IDs printed next to each row.

Class IDs start at 0 in first-appearance order in the test file, followed
by any additional classes in the training file. A class found only in the
test file has a zero-filled column because it cannot be predicted. A class
found only in the training file has a zero-filled row because no test
images have that actual class.

Organization:

The main idea of the project was to try to store each histogram into a struct containing the necessary information so the functions of classification could easily operate on them, while also having an additional struct made so to store the closest images after calculating the distance.
As such everything comes down to operating on two major image_histogram_vector test and training.

The insertion of an image in the closest training images vector is done by comparing if the latest image in the vector is larger than the distance from the new image and so on subsequently.

The count of classes is done by comparing each name with each other name in the distance_node vector.

Bugs:

-k 1junk is accepted as 1;
