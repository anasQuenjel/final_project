#include <stdio.h>
#include <string.h>

typedef struct {
    char word[50];
    int count;
    int length;
    int position[100];
} Word_info;

int main(){
    char text[2001];
    Word_info words[200];
    int word_count = 0;


    printf("\t\t\t\t\t***Wellcom to Search Engine***\n");
    printf("\n");
    printf("\t\t\t\t\t    ===Enter your text===\n\n\n\t\t\t\t==> ");

    fgets(text, sizeof(text), stdin);

    for (int i = 0; i < strlen(text); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] += 32;
        }
        if (!(text[i] >= 'a' && text[i] <= 'z')) {
            text[i] = ' ';
        }
    }
    printf("\t\t\n");
    printf("\t\t\t\t\t===Your text cleaning===\n");
    printf("\n");
    printf("\t\t\t\t==> %s\n", text);


    int p_of_position = 0;
    char stor_tok_word[50];


    char *key_p = strtok(text, " ");

    if (key_p != NULL) {
        strcpy(stor_tok_word, key_p);
    }

    while (key_p != NULL) {
        int word_found = -1;


        for (int i = 0; i < word_count; i++) {
            if (strcmp(words[i].word, stor_tok_word) == 0) {
                word_found = i;
                break;
            }
        }

        if (word_found == -1) {
            strcpy(words[word_count].word, stor_tok_word);
            words[word_count].count = 1;
            words[word_count].length = strlen(stor_tok_word);
            words[word_count].position[0] = p_of_position;
            word_count++;
        } else {
            int c = words[word_found].count;
            words[word_found].position[c] = p_of_position;
            words[word_found].count++;
        }

        p_of_position++;
        key_p = strtok(NULL, " ");
        if (key_p != NULL) {
            strcpy(stor_tok_word, key_p);
        }
    }


    printf("\t\t\n");
    printf("\t\t\t\t\t*---Word Statistics---*\n");
    printf("\t\n");
    for (int i = 0; i < word_count; i++) {

        printf("  ==> Word: %s | Count: %d | Length: %d | Positions: ",
               words[i].word, words[i].count, words[i].length);
        for (int j = 0; j < words[i].count; j++) {

            printf("%d ", words[i].position[j]);
        }
        printf("\n");
    }

    return 0;
}
