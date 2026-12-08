/* -*- C++ -*- vim: set syntax=cpp:
 * PURPOSE: File containing definition of token-identifier and
 *          a function that maps token identifiers to a string
 *          name.
 *
 * NOTE: This file has been created automatically by Quex.
 *       Visit quex.org for further info.
 *
 * DATE: Mon May 25 22:33:18 2026
 *
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_LexerForC__GENERATED_TOKEN_IDS
#define QUEX_INCLUDE_GUARD_LexerForC__GENERATED_TOKEN_IDS

/* Note: When multiple lexical analyzers are included, then their
 *       token prefix must differ! Use '--token-id-prefix'.                   */
#define QUEX_TKN_AMPERSANT          ((uint32_t)10004)
#define QUEX_TKN_AND                ((uint32_t)10005)
#define QUEX_TKN_ASSIGN_DIV         ((uint32_t)10006)
#define QUEX_TKN_ASSIGN_MINUS       ((uint32_t)10007)
#define QUEX_TKN_ASSIGN_MULT        ((uint32_t)10008)
#define QUEX_TKN_ASSIGN_PLUS        ((uint32_t)10009)
#define QUEX_TKN_BACKLASHED_NEWLINE ((uint32_t)10010)
#define QUEX_TKN_BRACKET_C          ((uint32_t)10011)
#define QUEX_TKN_BRACKET_O          ((uint32_t)10012)
#define QUEX_TKN_BREAK              ((uint32_t)10013)
#define QUEX_TKN_COLON              ((uint32_t)10014)
#define QUEX_TKN_COMMA              ((uint32_t)10015)
#define QUEX_TKN_CONST              ((uint32_t)10016)
#define QUEX_TKN_CONTINUE           ((uint32_t)10017)
#define QUEX_TKN_CORNER_BRACKET_C   ((uint32_t)10018)
#define QUEX_TKN_CORNER_BRACKET_O   ((uint32_t)10019)
#define QUEX_TKN_CURLY_BRACKET_C    ((uint32_t)10020)
#define QUEX_TKN_CURLY_BRACKET_O    ((uint32_t)10021)
#define QUEX_TKN_DEDENT             ((uint32_t)10000)
#define QUEX_TKN_DIV                ((uint32_t)10022)
#define QUEX_TKN_DO                 ((uint32_t)10023)
#define QUEX_TKN_DOT                ((uint32_t)10024)
#define QUEX_TKN_DOUBLE_HASH        ((uint32_t)10025)
#define QUEX_TKN_ELSE               ((uint32_t)10026)
#define QUEX_TKN_EQ                 ((uint32_t)10027)
#define QUEX_TKN_EXCLUSIVE_OR       ((uint32_t)10028)
#define QUEX_TKN_FAILURE            ((uint32_t)10029)
#define QUEX_TKN_FOR                ((uint32_t)10030)
#define QUEX_TKN_GREATER            ((uint32_t)10031)
#define QUEX_TKN_GR_EQ              ((uint32_t)10032)
#define QUEX_TKN_HASH               ((uint32_t)10033)
#define QUEX_TKN_IDENTIFIER         ((uint32_t)10034)
#define QUEX_TKN_IF                 ((uint32_t)10035)
#define QUEX_TKN_INDENT             ((uint32_t)10001)
#define QUEX_TKN_LESS               ((uint32_t)10036)
#define QUEX_TKN_LE_EQ              ((uint32_t)10037)
#define QUEX_TKN_LOGICAL_OR         ((uint32_t)10038)
#define QUEX_TKN_MINUS              ((uint32_t)10039)
#define QUEX_TKN_MODULO             ((uint32_t)10040)
#define QUEX_TKN_MULT               ((uint32_t)10041)
#define QUEX_TKN_NODENT             ((uint32_t)10002)
#define QUEX_TKN_NOT                ((uint32_t)10042)
#define QUEX_TKN_NOT_EQ             ((uint32_t)10043)
#define QUEX_TKN_NUMBER             ((uint32_t)10044)
#define QUEX_TKN_OP_ASSIGNMENT      ((uint32_t)10045)
#define QUEX_TKN_OR                 ((uint32_t)10046)
#define QUEX_TKN_PLUS               ((uint32_t)10047)
#define QUEX_TKN_PP_DEFINE          ((uint32_t)10048)
#define QUEX_TKN_PP_DEFINED         ((uint32_t)10049)
#define QUEX_TKN_PP_ELIF            ((uint32_t)10050)
#define QUEX_TKN_PP_ELSE            ((uint32_t)10051)
#define QUEX_TKN_PP_ENDIF           ((uint32_t)10052)
#define QUEX_TKN_PP_ERROR           ((uint32_t)10053)
#define QUEX_TKN_PP_IF              ((uint32_t)10054)
#define QUEX_TKN_PP_IFDEF           ((uint32_t)10055)
#define QUEX_TKN_PP_IFNDEF          ((uint32_t)10056)
#define QUEX_TKN_PP_INCLUDE         ((uint32_t)10057)
#define QUEX_TKN_PP_PRAGMA          ((uint32_t)10058)
#define QUEX_TKN_QUESTION_MARK      ((uint32_t)10059)
#define QUEX_TKN_QUOTED_CHAR        ((uint32_t)10060)
#define QUEX_TKN_SEMICOLON          ((uint32_t)10061)
#define QUEX_TKN_STRING             ((uint32_t)10062)
#define QUEX_TKN_STRUCT             ((uint32_t)10063)
#define QUEX_TKN_SWITCH             ((uint32_t)10064)
#define QUEX_TKN_TERMINATION        ((uint32_t)0)
#define QUEX_TKN_TILDE              ((uint32_t)10065)
#define QUEX_TKN_TYPE_CHAR          ((uint32_t)10066)
#define QUEX_TKN_TYPE_DOUBLE        ((uint32_t)10067)
#define QUEX_TKN_TYPE_FLOAT         ((uint32_t)10068)
#define QUEX_TKN_TYPE_INT           ((uint32_t)10069)
#define QUEX_TKN_TYPE_LONG          ((uint32_t)10070)
#define QUEX_TKN_TYPE_UNSIGNED      ((uint32_t)10071)
#define QUEX_TKN_UNINITIALIZED      ((uint32_t)10003)
#define QUEX_TKN_WHILE              ((uint32_t)10072)


#endif /* QUEX_INCLUDE_GUARD_LexerForC__GENERATED_TOKEN_IDS */