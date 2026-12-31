#ifdef GCWINNT
/* DANHANG.C: Worldgroup Hangman 2.0 for Windows NT, by The Labyrinth.
 *
 * Rebuilt from DANHANG.DLL of 1996-11-23. The names and comments are ours. Remarks that start with
 * "Original:" mark behaviour that looks like a mistake and is kept as it is.
 *
 * The first half serves the Windows client, which plays the game itself and only asks for files, words
 * and scores. The second half is the game for ANSI and ASCII terminals. */
#include "gcomm.h"                      /* the order matters: see HANDOFF.md                    */
#include "gcsp.h"
#include "gcspsrv.h"
#else
/* DANHANG.C: Worldgroup Hangman 2.0, by The Labyrinth.
 *
 * Rebuilt from DANHANG.DLL of 1995-12-22. The names and comments are ours. Remarks that start with
 * "Original:" mark behaviour that looks like a mistake and is kept as it is.
 *
 * The first half serves the Windows client, which plays the game itself and only asks for files, words
 * and scores. The second half is the game for ANSI and ASCII terminals. */
#include "gcomm.h"
#endif
#include "majorbbs.h"
#ifndef GCWINNT
#include "gcspsrv.h"
#endif
#include "danhang.h"
#include "hangman.h"
#include "license.h"

#ifdef GCWINNT
INT registered = 0; /* Whether the module accepted its registration setting. */
#else
int registered = 0; /* Whether the module accepted its registration setting. */
#endif

struct agent hangman_agent = { /* Callbacks for transfer requests from the Windows client. */
     "DANHANG",
     hangman_read,
     hangman_write,
     hangman_written,
     hangman_aborted
};

struct module hangman_module = { /* Terminal module callbacks registered with the host. */
     "",                                /* the name comes from DANHANG.MDF                      */
     NULL,
     hangman_input,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     hangman_shutdown
};

#ifdef GCWINNT
CHAR *registration;                     /* REGNO                                                */
#else
char *registration;                     /* REGNO                                                */
#endif
struct score player;                    /* the record being worked on                           */
#ifdef GCWINNT
INT hangman_state; /* Host state number assigned when the module registers. */
DFAFILE *scores; /* Handle for the persistent high-score records. */
CHAR *transfer;                         /* answer to the client, TRANSFER_SIZE bytes            */
HMCVFILE messages; /* Handle for the Hangman message catalog. */
#else
int hangman_state; /* Host state number assigned when the module registers. */
BTVFILE *scores; /* Handle for the persistent high-score records. */
char *transfer;                         /* answer to the client, TRANSFER_SIZE bytes            */
FILE *messages; /* Handle for the Hangman message catalog. */
#endif

/* Register the client agent and terminal module, then open the score file. */
#ifdef GCWINNT
VOID EXPORT init__danhang(VOID)
#else
void EXPORT init__daneleton(void)
#endif
{
     register_agent(&hangman_agent);
     stzcpy(hangman_module.descrp, gmdnam("danhang.MDF"), MNMSIZ);
     hangman_state = register_module(&hangman_module);
     dclmrq(sizeof(struct score));
     transfer = alcmem(TRANSFER_SIZE);
     messages = opnmsg("danhang.MCV");
#ifdef GCWINNT
     scores = dfaOpen("DANHANG.DAT", MAX_RECORD, NULL);
#else
     scores = opnbtv("DANHANG.DAT", MAX_RECORD);
#endif
     registration = stgopt(REGNO);
     registered = check_registration();
}

/* The client asks for something. */
#ifdef GCWINNT
VOID hangman_read(INT direction, struct saunam *name)
#else
void hangman_read(int direction, struct saunam *name)
#endif
{
#ifdef GCWINNT
     CHAR *request; /* Decoded client operation and its arguments. */
     LONG points; /* Score adjustment reported by the client. */
     CHAR file[256]; /* Client-requested file name. */
#else
     char *request; /* Decoded client operation and its arguments. */
     long points; /* Score adjustment reported by the client. */
     char file[256]; /* Client-requested file name. */
#endif

     if (stdchk("")) {
          request = cnvs2d(name);
          if (samepatu("saf:getman", request, FALSE)) {
               strcpy(file, itemidxd(request, 1, " "));
               if (file_exists(spr("DANHANG\\DATA\\%s", file))) {
#ifdef GCWINNT
                    rsp2read(name, WHOLE_STRING, spr("DANHANG\\DATA\\%s", file), NULL);
               }
               else {
                    rejectreq();
#else
                    rsp2read(name, WHOLE_STRING, spr("DANHANG\\DATA\\%s", file));
                    return;
#endif
               }
          }
          else if (samepatu("sa:danhang_reginfo", request, FALSE)) {
               setmem(transfer, TRANSFER_SIZE, 0);
#ifdef GCWINNT
               /* as if/else, BCC32 gives a register to transfer and not to the texts */
               registered ? strcpy(transfer, "YES") : strcpy(transfer, "NO");
#else
               if (registered) {
                    strcpy(transfer, "YES");
               }
               else {
                    strcpy(transfer, "NO");
               }
#endif
               transfer[strlen(transfer)] = '\t';
#ifdef GCWINNT
               rsp2read(name, strlen(transfer), transfer, NULL);
#else
               rsp2read(name, strlen(transfer), transfer);
               return;
#endif
          }
          else if (samepatu("sa:danhang_getscores", request, TRUE)) {
               load_score(usaptr->userid, &player);
               setmem(transfer, TRANSFER_SIZE, 0);
               strcat(transfer, l2as(player.wins));
               transfer[strlen(transfer)] = '\t';
               strcat(transfer, l2as(player.losses));
               transfer[strlen(transfer)] = '\t';
               strcat(transfer, l2as(player.points));
               transfer[strlen(transfer)] = '\t';
#ifdef GCWINNT
               rsp2read(name, WHOLE_STRING, transfer, NULL);
#else
               rsp2read(name, WHOLE_STRING, transfer);
               return;
#endif
          }
          else if (samepatu("sa:danhang_winner", request, FALSE)) {
               points = atol(itemidxd(request, 1, " "));
               load_score(usaptr->userid, &player);
               player.wins++;
               player.points += points;
               save_score(&player);
#ifdef GCWINNT
               rsp2read(name, WHOLE_STRING, "OK", NULL);
#else
               rsp2read(name, WHOLE_STRING, "OK");
               return;
#endif
          }
          else if (samepatu("sa:danhang_looser", request, FALSE)) {
               points = atol(itemidxd(request, 1, " "));
               load_score(usaptr->userid, &player);
               player.losses++;
               player.points -= points;
               save_score(&player);
#ifdef GCWINNT
               rsp2read(name, WHOLE_STRING, "OK", NULL);
#else
               rsp2read(name, WHOLE_STRING, "OK");
               return;
#endif
          }
          else if (samepatu("sa:danhang_sendhighscores", request, FALSE)) {
               pack_top_scores();
#ifdef GCWINNT
               rsp2read(name, WHOLE_STRING, transfer, NULL);
#else
               rsp2read(name, WHOLE_STRING, transfer);
               return;
#endif
          }
          else if (samepatu("sa:danhang_gethardword", request, FALSE)) {
               if (pick_word(transfer, TRUE)) {
#ifdef GCWINNT
                    rsp2read(NULL, WHOLE_STRING, transfer, NULL);
               }
               else {
                    rejectreq();
#else
                    rsp2read(NULL, WHOLE_STRING, transfer);
                    return;
#endif
               }
          }
          else if (samepatu("sa:danhang_geteasyword", request, FALSE)) {
               if (pick_word(transfer, FALSE)) {
#ifdef GCWINNT
                    rsp2read(NULL, WHOLE_STRING, transfer, NULL);
               }
               else {
                    rejectreq();
#else
                    rsp2read(NULL, WHOLE_STRING, transfer);
                    return;
#endif
               }
          }
#ifdef GCWINNT
          else {
               rejectreq();
          }
#endif
     }
#ifdef GCWINNT
     else {
          rejectreq();
     }
#else
     rejectreq();
#endif
}

/* The client sends something. It only says goodbye. */
#ifdef GCWINNT
VOID hangman_write(struct saunam *name, USHORT length, VOID *value)
#else
void hangman_write(struct saunam *name, unsigned length, void *value)
#endif
{
#ifdef GCWINNT
     CHAR *request; /* Decoded client operation and its arguments. */
#else
     char *request; /* Decoded client operation and its arguments. */
#endif

#ifdef GCWINNT
     (VOID)name;                        /* no code, but BCC32 then keeps name in a register     */
#endif
     if (stdchk("")) {
          request = cnvs2d(name);
          if (samepatu("sa:danhang_shutdown", request, FALSE)) {
               strcpy(transfer, "OK");
#ifdef GCWINNT
               rsp2write(TRUE, WHOLE_STRING, transfer, NULL);
          }
          else {
               rejectreq();
#else
               rsp2write(TRUE, WHOLE_STRING, transfer);
               return;
#endif
          }
     }
#ifdef GCWINNT
     else {
          rejectreq();
     }
#else
     rejectreq();
#endif
}

/* Reject a deferred write reported by the client agent. */
#ifdef GCWINNT
VOID hangman_written(VOID)
#else
void hangman_written(void)
#endif
{
     if (iswrite()) {
          rejectreq();
     }
}

/* Accept the agent's abort notification without changing game state. */
#ifdef GCWINNT
VOID hangman_aborted(VOID)
#else
void hangman_aborted(void)
#endif
{
     if (iswrite()) {
     }
}

/* Test whether a file is available for a client read. */
#ifdef GCWINNT
INT file_exists(CHAR *path)
#else
int file_exists(char *path)
#endif
{
#ifdef GCWINNT
     struct ffblk found;
#else
     struct fndblk found;
#endif

     return(fnd1st(&found, path, 0));
}

/* Original: never called. */
#ifdef GCWINNT
LONG file_size(CHAR *path)
#else
long file_size(char *path)
#endif
{
#ifdef GCWINNT
     struct ffblk found;
#else
     struct fndblk found;
#endif

     if (fnd1st(&found, path, 0)) {
#ifdef GCWINNT
          return(found.ff_fsize);
#else
          return(found.size);
#endif
     }
     return(-1L);
}

/* Original: never called. */
#ifdef GCWINNT
VOID debug_line(CHAR *text)
#else
void debug_line(char *text)
#endif
{
     FILE *log;

     log = fopen("BLTDEBUG.OUT", "at");
     fprintf(log, "%s\n", text);
     fclose(log);
}

/* Reads a user's record, or starts an empty one. */
#ifdef GCWINNT
VOID load_score(CHAR *userid, struct score *record)
#else
void load_score(char *userid, struct score *record)
#endif
{
#ifdef GCWINNT
     dfaSetBlk(scores);
#else
     setbtv(scores);
#endif
     setmem(record, sizeof(struct score), 0);
     strcpy(record->userid, userid);
#ifdef GCWINNT
     if (!dfaAcqEQ(record, record->userid, BY_NAME)) {
#else
     if (!acqbtv(record, record->userid, BY_NAME)) {
#endif
          strcpy(record->userid, userid);
          record->time = dctime("01:01:01");
          record->date = dcdate("12/31/80");
          record->wins = 0L;
          record->losses = 0L;
          record->points = 0L;
#ifdef GCWINNT
          dfaInsertV(record, sizeof(struct score));
#else
          invbtv(record, sizeof(struct score));
#endif
     }
#ifdef GCWINNT
     dfaRstBlk();
#else
     rstbtv();
#endif
}

/* Writes the current user's record. */
#ifdef GCWINNT
VOID save_score(struct score *record)
#else
void save_score(struct score *record)
#endif
{
#ifdef GCWINNT
     dfaSetBlk(scores);
#else
     setbtv(scores);
#endif
     strcpy(record->userid, usaptr->userid);
#ifdef GCWINNT
     if (dfaAcqEQ(NULL, record->userid, BY_NAME)) {
#else
     if (acqbtv(NULL, record->userid, BY_NAME)) {
#endif
          record->date = today();
          record->time = now();
#ifdef GCWINNT
          dfaUpdateV(record, sizeof(struct score));
#else
          upvbtv(record, sizeof(struct score));
#endif
     }
     else {
          record->date = today();
          record->time = now();
#ifdef GCWINNT
          dfaInsertV(record, sizeof(struct score));
#else
          invbtv(record, sizeof(struct score));
#endif
     }
#ifdef GCWINNT
     dfaRstBlk();
#else
     rstbtv();
#endif
}

/* Copies a random word. INDEX.DAT holds the number of words, then their places in DICT.DAT.
 *
 * Original: number 0 takes the number of words for a place and copies the end of some other word, and the
 * last word is never chosen. */
#ifdef GCWINNT
INT pick_word(CHAR *word, INT hard)
#else
int pick_word(char *word, int hard)
#endif
{
     FILE *dictionary, *index;
#ifdef GCWINNT
     LONG words;
     LONG number;
     LONG place;
     INT i;
     CHAR found[LINE_SIZE];
#else
     long words;
     long number;
     long place;
     int i;
     char found[LINE_SIZE];
#endif

     if ((index = fopen("DANHANG\\DATA\\INDEX.DAT", "rb")) == NULL) {
          return(FALSE);
     }
     if ((dictionary = fopen("DANHANG\\DATA\\DICT.DAT", "rb")) == NULL) {
          fclose(index);
          return(FALSE);
     }
#ifdef GCWINNT
     fread(&words, sizeof(LONG), 1, index);
#else
     fread(&words, sizeof(long), 1, index);
#endif
     srand((unsigned)time(NULL));
     do {
          number = random(words);
#ifdef GCWINNT
          fseek(index, number * sizeof(LONG), SEEK_SET);
          fread(&place, sizeof(LONG), 1, index);
#else
          fseek(index, number * sizeof(long), SEEK_SET);
          fread(&place, sizeof(long), 1, index);
#endif
          fseek(dictionary, place, SEEK_SET);
          i = -1;
          do {
               i++;
               fread(&found[i], 1, 1, dictionary);
          } while (found[i] != '\0');
     } while ((hard && strlen(found) <= LONG_WORD) || (!hard && strlen(found) > LONG_WORD));
     strcpy(word, found);
     fclose(index);
     fclose(dictionary);
     return(TRUE);
}

#ifdef GCWINNT
/* The high score list, for a terminal.
 *
 * Original: the next record is the first one with fewer points, so of several players with the same score
 * only one is listed. The DOS version lists them all. */
VOID print_top_scores(VOID)
#else
/* The high score list, for a terminal. */
void print_top_scores(void)
#endif
{
#ifdef GCWINNT
     INT lines;
#else
     int lines;
#endif

#ifdef GCWINNT
     dfaSetBlk(scores);
#else
     setbtv(scores);
#endif
     lines = 0;
#ifdef GCWINNT
     if (dfaAcqHI(&player, BY_SCORE)) {
#else
     if (ahibtv(&player, BY_SCORE)) {
#endif
          lines++;
          prfmsg(HIGHHEAD);
          prfmsg(HIGHLINE, player.userid, l2as(player.points));
#ifdef GCWINNT
          while (dfaAcqLT(&player, scores->key, BY_SCORE) && lines < TOP_SCORES) {
#else
          while (qprbtv() && lines < TOP_SCORES) {
               gcrbtv(&player, BY_SCORE);
#endif
               lines++;
               prfmsg(HIGHLINE, player.userid, l2as(player.points));
          }
     }
#ifdef GCWINNT
     dfaRstBlk();
#else
     rstbtv();
#endif
     prfmsg(usrptr->substt = HIGHEND);
}

#ifdef GCWINNT
/* The high score list, for the client: name, wins, losses and points, each with a tab after it.
 * Original: leaves out equal scores too. */
VOID pack_top_scores(VOID)
#else
/* The high score list, for the client: name, wins, losses and points, each with a tab after it. */
void pack_top_scores(void)
#endif
{
#ifdef GCWINNT
     INT lines;
#else
     int lines;
#endif

#ifdef GCWINNT
     dfaSetBlk(scores);
#else
     setbtv(scores);
#endif
     setmem(transfer, TRANSFER_SIZE, 0);
     lines = 0;
#ifdef GCWINNT
     if (dfaAcqHI(&player, BY_SCORE)) {
#else
     if (ahibtv(&player, BY_SCORE)) {
#endif
          lines++;
          strcat(transfer, player.userid);
          transfer[strlen(transfer)] = '\t';
          strcat(transfer, l2as(player.wins));
          transfer[strlen(transfer)] = '\t';
          strcat(transfer, l2as(player.losses));
          transfer[strlen(transfer)] = '\t';
          strcat(transfer, l2as(player.points));
          transfer[strlen(transfer)] = '\t';
#ifdef GCWINNT
          while (dfaAcqLT(&player, scores->key, BY_SCORE) && lines < TOP_SCORES) {
#else
          while (qprbtv() && lines < TOP_SCORES) {
               gcrbtv(&player, BY_SCORE);
#endif
               lines++;
               strcat(transfer, player.userid);
               transfer[strlen(transfer)] = '\t';
               strcat(transfer, l2as(player.wins));
               transfer[strlen(transfer)] = '\t';
               strcat(transfer, l2as(player.losses));
               transfer[strlen(transfer)] = '\t';
               strcat(transfer, l2as(player.points));
               transfer[strlen(transfer)] = '\t';
          }
     }
#ifdef GCWINNT
     dfaRstBlk();
#else
     rstbtv();
#endif
}

/* Close the score database during host shutdown. */
#ifdef GCWINNT
VOID hangman_shutdown(VOID)
#else
void hangman_shutdown(void)
#endif
{
#ifdef GCWINNT
     dfaClose(scores);
#else
     clsbtv(scores);
#endif
}

/* Is REGNO the number that belongs to this system? */
#ifdef GCWINNT
INT check_registration(VOID)
#else
int check_registration(void)
#endif
{
#ifdef GCWINNT
     INT i;
     CHAR digit[2];
     LONG total;
#else
     int i;
     char digit[2];
     long total;
#endif

     digit[1] = '\0';
     total = CHECK_START;
     for (i = 0; i < CHECK_DIGITS; i++) {
          digit[0] = bturno[i];
          total += atol(digit) * (i + 1 + CHECK_WEIGHT);
     }
     if (sameas(l2as(total), registration)) {
          return(TRUE);
     }
     return(FALSE);
}

/* A line from a terminal. */
#ifdef GCWINNT
GBOOL hangman_input(VOID)
#else
int hangman_input(void)
#endif
{
#ifdef GCWINNT
     CHAR choice;
#else
     char choice;
#endif

#ifdef GCWINNT
     if (usrptr->state != hangman_state) {
          return(1);
     }
     setmbk(messages);
     bgncnc();
     do {
          switch (usrptr->substt) {
          case 0:
               if (cncchr()) {
               }
               prfmsg(usrptr->substt = MAINMENU);
               break;
          case MAINMENU:
               choice = cncchr();
               switch (choice) {
               case 'X':
                    return(0);
               case 'P':
                    prfmsg(usrptr->substt = DIFF);
#else
     if (usrptr->state == hangman_state) {
          setmbk(messages);
          bgncnc();
          do {
               switch (usrptr->substt) {
               case 0:
                    cncchr();
                    prfmsg(usrptr->substt = MAINMENU);
#endif
                    break;
#ifdef GCWINNT
               case 'H':
                    print_top_scores();
#else
               case HIGHEND:
               case WIN:
                    prfmsg(usrptr->substt = MAINMENU);
                    break;
               case MAINMENU:
                    choice = cncchr();
                    switch (choice) {
                    case 'X':
                         return(0);
                    case 'H':
                         print_top_scores();
                         break;
                    case 'P':
                         prfmsg(usrptr->substt = DIFF);
                         break;
                    default:
                         prfmsg(usrptr->substt = MAINMENU);
                         break;
                    }
                    break;
               case DIFF:
                    choice = cncchr();
                    switch (choice) {
                    case 'X':
                         prfmsg(usrptr->substt = MAINMENU);
                         break;
                    case '1':
                         setmem(vdaptr, vdasiz, 0);
                         GAME->level = SIMPLE;
                         GAME->misses = 0;
                         load_score(usaptr->userid, &GAME->score);
                         pick_word(GAME->word, FALSE);
                         guess(0);
                         break;
                    case '2':
                         setmem(vdaptr, vdasiz, 0);
                         GAME->level = AVERAGE;
                         GAME->misses = 0;
                         load_score(usaptr->userid, &GAME->score);
                         pick_word(GAME->word, FALSE);
                         guess(0);
                         break;
                    case '3':
                         setmem(vdaptr, vdasiz, 0);
                         GAME->level = MODERATE;
                         GAME->misses = 0;
                         load_score(usaptr->userid, &GAME->score);
                         pick_word(GAME->word, TRUE);
                         guess(0);
                         break;
                    case '4':
                         setmem(vdaptr, vdasiz, 0);
                         GAME->level = DIFFICULT;
                         GAME->misses = 0;
                         load_score(usaptr->userid, &GAME->score);
                         pick_word(GAME->word, TRUE);
                         guess(0);
                         break;
                    default:
                         prfmsg(usrptr->substt = DIFF);
                         break;
                    }
                    break;
               case GUESS:
                    choice = cncchr();
                    guess(choice);
#endif
                    break;
               default:
                    prfmsg(usrptr->substt = MAINMENU);
                    break;
               }
#ifdef GCWINNT
               break;
          case HIGHEND:
               prfmsg(usrptr->substt = MAINMENU);
               break;
          case WIN:
               prfmsg(usrptr->substt = MAINMENU);
               break;
          case DIFF:
               choice = cncchr();
               switch (choice) {
               case 'X':
                    prfmsg(usrptr->substt = MAINMENU);
                    break;
               case '1':
                    setmem(vdaptr, vdasiz, 0);
                    GAME->level = SIMPLE;
                    GAME->misses = 0;
                    load_score(usaptr->userid, &GAME->score);
                    pick_word(GAME->word, FALSE);
                    guess(0);
                    break;
               case '2':
                    setmem(vdaptr, vdasiz, 0);
                    GAME->level = AVERAGE;
                    GAME->misses = 0;
                    load_score(usaptr->userid, &GAME->score);
                    pick_word(GAME->word, FALSE);
                    guess(0);
                    break;
               case '3':
                    setmem(vdaptr, vdasiz, 0);
                    GAME->level = MODERATE;
                    GAME->misses = 0;
                    load_score(usaptr->userid, &GAME->score);
                    pick_word(GAME->word, TRUE);
                    guess(0);
                    break;
               case '4':
                    setmem(vdaptr, vdasiz, 0);
                    GAME->level = DIFFICULT;
                    GAME->misses = 0;
                    load_score(usaptr->userid, &GAME->score);
                    pick_word(GAME->word, TRUE);
                    guess(0);
                    break;
               default:
                    prfmsg(usrptr->substt = DIFF);
                    break;
               }
               break;
          case GUESS:
               choice = cncchr();
               guess(choice);
               break;
          default:
               prfmsg(usrptr->substt = MAINMENU);
               break;
          }
     } while (!endcnc());
     outprf(usrnum);
#else
          } while (!endcnc());
          outprf(usrnum);
     }
#endif
     return(1);
}

/* Takes a letter (0: none) and shows the game. */
#ifdef GCWINNT
VOID guess(CHAR letter)
#else
void guess(char letter)
#endif
{
#ifdef GCWINNT
     INT picture;
#else
     int picture;
#endif

#ifdef GCWINNT
     if (letter >= 'A') {
          if (GAME->guessed[letter] != letter) {
               GAME->guessed[letter] = letter;
               if (!in_word(letter)) {
                    GAME->misses++;
               }
#else
     if (letter >= 'A' && GAME->guessed[letter] != letter) {
          GAME->guessed[letter] = letter;
          if (!in_word(letter)) {
               GAME->misses++;
#endif
          }
     }
     switch (GAME->misses) {
     case 0:
          picture = MAN0;
          break;
     case 1:
          picture = MAN1;
          break;
     case 2:
          picture = MAN2;
          break;
     case 3:
          if (GAME->level == SIMPLE || GAME->level == MODERATE) {
               picture = MAN3;
          }
          else {
               picture = MAN4;
          }
          break;
     case 4:
          if (GAME->level == SIMPLE || GAME->level == MODERATE) {
               picture = MAN4;
          }
          else {
               picture = MAN6;
          }
          break;
     case 5:
          if (GAME->level == SIMPLE || GAME->level == MODERATE) {
               picture = MAN5;
          }
          else {
               picture = MAN8;
          }
          break;
     case 6:
          if (GAME->level == SIMPLE || GAME->level == MODERATE) {
               picture = MAN6;
          }
          else {
               lose_game();
               return;
          }
          break;
     case 7:
          picture = MAN7;
          break;
     case 8:
          picture = MAN8;
          break;
     case 9:
          picture = MAN9;
          break;
     case 10:
          lose_game();
          return;
     }
     prfmsg(GUESSHD);
     print_letters();
     prfmsg(picture, l2as(GAME->score.wins), l2as(GAME->score.losses), l2as(GAME->score.points));
     if (print_word()) {
          clrprf();
          win_game();
     }
     else {
          prfmsg(usrptr->substt = GUESS);
     }
}

/* Reveal the word and record the user's loss. */
#ifdef GCWINNT
VOID lose_game(VOID)
#else
void lose_game(void)
#endif
{
     prfmsg(usrptr->substt = DEAD, GAME->word);
     load_score(usaptr->userid, &player);
     player.losses++;
     switch (GAME->level) {
     case SIMPLE:
          player.points -= 10;
          break;
     case AVERAGE:
          player.points -= 20;
          break;
     case MODERATE:
          player.points -= 30;
          break;
     case DIFFICULT:
          player.points -= 40;
          break;
     }
     save_score(&player);
}

/* Credit the level's points and record the user's win. */
#ifdef GCWINNT
VOID win_game(VOID)
#else
void win_game(void)
#endif
{
     prfmsg(usrptr->substt = WIN);
     load_score(usaptr->userid, &player);
     player.wins++;
     switch (GAME->level) {
     case SIMPLE:
          player.points += 10;
          break;
     case AVERAGE:
          player.points += 20;
          break;
     case MODERATE:
          player.points += 30;
          break;
     case DIFFICULT:
          player.points += 40;
          break;
     }
     save_score(&player);
}

/* The alphabet, with the letters tried so far marked. */
#ifdef GCWINNT
VOID print_letters(VOID)
#else
void print_letters(void)
#endif
{
#ifdef GCWINNT
     CHAR letter;
#else
     char letter;
#endif

     for (letter = 'A'; letter <= 'Z'; letter++) {
          if (GAME->guessed[letter] == letter) {
               prfmsg(USEDLTR, letter);
          }
          else {
               prfmsg(FREELTR, letter);
          }
     }
}

/* Test whether the guessed character occurs in the secret word. */
#ifdef GCWINNT
INT in_word(CHAR letter)
#else
int in_word(char letter)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     for (i = 0; i < strlen(GAME->word); i++) {
          if (toupper(GAME->word[i]) == letter) {
               return(TRUE);
          }
     }
     return(FALSE);
}

/* The word with a line for each letter still missing. Says whether none is. */
#ifdef GCWINNT
INT print_word(VOID)
#else
int print_word(void)
#endif
{
#ifdef GCWINNT
     INT i;
     INT complete;
#else
     int i;
     int complete;
#endif

     complete = TRUE;
     setmem(vdatmp, vdasiz, 0);
     for (i = 0; i < strlen(GAME->word); i++) {
          if (GAME->guessed[toupper(GAME->word[i])] == toupper(GAME->word[i])) {
               prfmsg(LETTER, toupper(GAME->word[i]));
          }
          else {
               prfmsg(LETTER, '_');
               complete = FALSE;
          }
     }
     return(complete);
}
