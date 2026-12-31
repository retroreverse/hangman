#ifdef GCWINNT
/* HANGMAN.H: records, constants and prototypes of Worldgroup Hangman 2.0 for Windows NT. The names are ours. */
#else
/* HANGMAN.H: records, constants and prototypes of Worldgroup Hangman 2.0. The names are ours. */
#endif

#define TRANSFER_SIZE   0x4000          /* longest answer to the client                         */
#define MAX_RECORD      128             /* record size DANHANG.DAT is opened with               */
#define TOP_SCORES      10              /* lines of the high score list                         */
#define LONG_WORD       6               /* a hard word has more letters than this               */
#define BY_NAME         0               /* DANHANG.DAT, key 0: user id                          */
#define BY_SCORE        1               /* DANHANG.DAT, key 1: score                            */
#define GUESSED_SIZE    255             /* one place for each character code                    */
#define WORD_SIZE       50
#define LINE_SIZE       128
#define WHOLE_STRING    (-1)            /* length of an answer that is a string                 */

/* the four games; the odd ones allow ten wrong guesses, the others six */
#define SIMPLE          1               /* easy word, 10 points                                 */
#define AVERAGE         2               /* easy word, 20 points                                 */
#define MODERATE        3               /* hard word, 30 points                                 */
#define DIFFICULT       4               /* hard word, 40 points                                 */

/* a record of DANHANG.DAT */
struct score {
#ifdef GCWINNT
     CHAR userid[UIDSIZ]; /* User ID used as the primary score key. */
     LONG points; /* Cumulative points used for high-score ordering. */
     INT date;                          /* last change, DOS format                              */
     INT time; /* Time of the last record update in DOS format. */
     LONG wins; /* Number of completed games won. */
     LONG losses; /* Number of completed games lost. */
     CHAR spare[28]; /* Reserved on-disk bytes. */
#else
     char userid[UIDSIZ]; /* User ID used as the primary score key. */
     long points; /* Cumulative points used for high-score ordering. */
     int date;                          /* last change, DOS format                              */
     int time; /* Time of the last record update in DOS format. */
     long wins; /* Number of completed games won. */
     long losses; /* Number of completed games lost. */
     char spare[28]; /* Reserved on-disk bytes. */
#endif
};

/* a terminal user's game, kept in the volatile data area */
struct game {
#ifdef GCWINNT
     INT level;                         /* SIMPLE to DIFFICULT                                  */
     CHAR word[WORD_SIZE]; /* Secret word selected for this round. */
     INT misses;                        /* wrong guesses so far                                 */
     CHAR guessed[GUESSED_SIZE];        /* guessed[c] is c once the letter c was tried          */
#else
     int level;                         /* SIMPLE to DIFFICULT                                  */
     char word[WORD_SIZE]; /* Secret word selected for this round. */
     int misses;                        /* wrong guesses so far                                 */
     char guessed[GUESSED_SIZE];        /* guessed[c] is c once the letter c was tried          */
#endif
     struct score score;                /* the user's score when the game began                 */
};

#define GAME ((struct game *)vdaptr)

#ifdef GCWINNT
VOID EXPORT init__danhang(VOID);
VOID hangman_read(INT direction, struct saunam *name);
VOID hangman_write(struct saunam *name, USHORT length, VOID *value);
VOID hangman_written(VOID);
VOID hangman_aborted(VOID);
GBOOL hangman_input(VOID);
VOID hangman_shutdown(VOID);
#else
void EXPORT init__daneleton(void);
void hangman_read(int direction, struct saunam *name);
void hangman_write(struct saunam *name, unsigned length, void *value);
void hangman_written(void);
void hangman_aborted(void);
int hangman_input(void);
void hangman_shutdown(void);
#endif

#ifdef GCWINNT
INT file_exists(CHAR *path);
LONG file_size(CHAR *path);
VOID debug_line(CHAR *text);
#else
int file_exists(char *path);
long file_size(char *path);
void debug_line(char *text);
#endif

#ifdef GCWINNT
VOID load_score(CHAR *userid, struct score *record);
VOID save_score(struct score *record);
INT pick_word(CHAR *word, INT hard);
VOID print_top_scores(VOID);
VOID pack_top_scores(VOID);
INT check_registration(VOID);
#else
void load_score(char *userid, struct score *record);
void save_score(struct score *record);
int pick_word(char *word, int hard);
void print_top_scores(void);
void pack_top_scores(void);
int check_registration(void);
#endif

#ifdef GCWINNT
VOID guess(CHAR letter);
VOID lose_game(VOID);
VOID win_game(VOID);
VOID print_letters(VOID);
INT in_word(CHAR letter);
INT print_word(VOID);
#else
void guess(char letter);
void lose_game(void);
void win_game(void);
void print_letters(void);
int in_word(char letter);
int print_word(void);
#endif
