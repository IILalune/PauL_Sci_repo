/**
 * @file text_io.h
 * @brief Reading text files and splitting text into words.
 */
#ifndef TEXT_IO_H_
#define TEXT_IO_H_

#include <string>
#include <vector>

/**
 * Reads a whole text file.
 *
 * @param[in] path the path of the file
 * @return the contents of the file
 * @throw std::runtime_error if the file cannot be opened
 */
std::string readFile(const std::string& path);

/**
 * Splits text into words. A word is a run of letters (A-Z, a-z) and digits;
 * every other character (spaces, punctuation, hyphens, apostrophes) ends a
 * word. Letters are converted to lowercase, so "Hash-Table!" gives "hash"
 * and "table".
 *
 * @param[in] text the text to split
 * @return the words, in order, with repeats
 */
std::vector<std::string> tokenize(const std::string& text);

/**
 * Lists the .txt files in a directory.
 *
 * @param[in] directory the path of the directory
 * @return the paths of the files, sorted by file name
 * @throw std::runtime_error if the directory cannot be read
 */
std::vector<std::string> listTextFiles(const std::string& directory);

/** @return the file name at the end of a path, without the directories. */
std::string getFileName(const std::string& path);

#endif  // TEXT_IO_H_
