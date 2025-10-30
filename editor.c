/**
 * NWEN Assignment 1
 * 
 */

#include <stdio.h>
#include <string.h>
#include "editor.h"

/** 
 * TASK 1
 * Inserts and replaces a Char in the Char[] at the specified pos
 * Makes sure that there is space in the buffer, and that pos is within bounds of buffer.
 * Shifts from the end of the buffer to the right to make room for new char. 
 */
int editor_insert_char(char editing_buffer[], int editing_buflen, char to_insert, int pos){
    if (pos < 0 || pos >= editing_buflen) return 0; 
    if (editing_buffer[editing_buflen - 1] != '\0') return 0; 

    for (int i = editing_buflen - 1; i > pos; i--) editing_buffer[i] = editing_buffer[i-1];

    editing_buffer[pos] = to_insert;
    return 1; 
}

/** 
 * TASK 2
 * Delete the first occurrence of the character in the editing buffer.
 * Shifts everything to the left if the char needing deletion is found.
 */
int editor_delete_char(char editing_buffer[], int editing_buflen, char to_delete, int offset){
	if(offset < 0 || offset >= editing_buflen) return 0;

	int found = 0;
	for(int i = offset; i < editing_buflen-1; i++){
		if(editing_buffer[i] == to_delete || found == 1){
			found = 1;
			editing_buffer[i] = editing_buffer[i+1];
		}
	}
	if(!found) return 0;
	editing_buffer[editing_buflen - 1] = '\0';
	return 1;
}

/**	
 * TASK 3
 * Replace the first occurrence of the string in the editing buffer.
 */

int findStrIndex(const char *editing_buffer, int editing_buflen, const char *str, int offset);
void shiftRight(char *editing_buffer, int editing_buflen, int shiftAmount, int endIndex);
void shiftLeft(char *editing_buffer, int editing_buflen, int shiftAmount, int endIndex);

int editor_replace_str(char editing_buffer[], int editing_buflen, const char *str, const char *replacement, int offset){
	int strLength = strlen(str);
	int repLength = strlen(replacement);

	if(offset < 0 || offset >= editing_buflen || str == NULL || str[0] == '0') return -1;

	// Get the index of the first char of str
	int strIndex = findStrIndex(editing_buffer, editing_buflen, str, offset);
	if(strIndex == -1) return -1;

	// Shift chars right or left depending if length of replacement and str are uneven.
	int shiftAmount, endIndex;
	if(repLength > strLength) shiftRight(editing_buffer, editing_buflen, repLength-strLength, strIndex+strLength);
	else if(strLength > repLength) shiftLeft(editing_buffer, editing_buflen, strLength-repLength, strIndex+repLength);

	for(int i = 0; i <  repLength; i++) editing_buffer[i + strIndex] = replacement[i];

	return strIndex + repLength -1;
}

/** 
 * Finds and returns the index of the first char of str.
 * Returns -1 otherwise.
 */
int findStrIndex(const char *editing_buffer, int editing_buflen, const char *str, int offset){
    for (int i = offset; i <= editing_buflen - 1; i++) 
    	if(editing_buffer[i] == str[0]) return i;
    return -1;
}

/** 
 * Shifts every char after str to the right if the replacement length is longer than the str length.
 */
void shiftRight(char *editing_buffer, int editing_buflen, int shiftAmount, int endIndex){
	for(int i = editing_buflen -1; i >= endIndex; i--)
		editing_buffer[i] = editing_buffer[i - shiftAmount];
}

/** 
 * Shifts every char after str to the left if the replacement length is shorter than the str length.
 */
void shiftLeft(char *editing_buffer, int editing_buflen, int shiftAmount, int endIndex){
	for(int i = endIndex; i < editing_buflen - shiftAmount; i++){
		if(i + shiftAmount < editing_buflen) editing_buffer[i] = editing_buffer[i + shiftAmount];
		else editing_buffer[i] = '\0';
	}
}

/**
 * Task 4.
 * Replace all occurrences of the string in the editing buffer.
 * Initially set every cell in 2D array to null char
 */

void editor_view(int rows, int cols, char viewing_buffer[rows][cols], const char editing_buffer[], int editing_buflen, int wrap){
	for(int i = 0; i < rows; i++){
		for(int j = 0; j < cols; j++){
			viewing_buffer[i][j] = '\0';
		}
	}

	int row = 0, col = 0;

	for(int i = 0; i < editing_buflen; i++){
		if(editing_buffer[i] == '\0' || row >= rows) break;

		char curChar = editing_buffer[i];

		// Go to next row and reset col if there's an \n
		if(curChar == '\n'){
			row ++; 
			col = 0;
		}
		else {
			// Add char to viewing buffer
			if(col < cols - 1){
				viewing_buffer[row][col] = curChar;
				col++;
			}
			// If col has exceeded cols, only do something if it's a wrap
			else if(wrap){
				row++; 
				col = 0;
				if(row < rows){
					viewing_buffer[row][col] = curChar;
					col++;
				}
			}
		}
	}
}

