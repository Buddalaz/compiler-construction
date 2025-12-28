/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symbol_table.h"
#include "semantic.h"
#include "codegen.h" 

extern int yylex();
extern int line_num, col_num;
extern FILE *yyin;

FILE *derivation_file;
FILE *ast_file;
int derivation_step = 1;

ASTNode *root = NULL;

void yyerror(const char *s);
void print_derivation(const char *rule);
void syntax_error_recovery();

#line 95 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INTEGER_LIT = 3,                /* INTEGER_LIT  */
  YYSYMBOL_FLOAT_LIT = 4,                  /* FLOAT_LIT  */
  YYSYMBOL_ID = 5,                         /* ID  */
  YYSYMBOL_CLASS = 6,                      /* CLASS  */
  YYSYMBOL_IMPLEMENT = 7,                  /* IMPLEMENT  */
  YYSYMBOL_FUNC = 8,                       /* FUNC  */
  YYSYMBOL_CONSTRUCTOR = 9,                /* CONSTRUCTOR  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_THEN = 11,                      /* THEN  */
  YYSYMBOL_ELSE = 12,                      /* ELSE  */
  YYSYMBOL_WHILE = 13,                     /* WHILE  */
  YYSYMBOL_READ = 14,                      /* READ  */
  YYSYMBOL_WRITE = 15,                     /* WRITE  */
  YYSYMBOL_RETURN = 16,                    /* RETURN  */
  YYSYMBOL_PUBLIC = 17,                    /* PUBLIC  */
  YYSYMBOL_PRIVATE = 18,                   /* PRIVATE  */
  YYSYMBOL_LOCAL = 19,                     /* LOCAL  */
  YYSYMBOL_ATTRIBUTE = 20,                 /* ATTRIBUTE  */
  YYSYMBOL_ISA = 21,                       /* ISA  */
  YYSYMBOL_SELF = 22,                      /* SELF  */
  YYSYMBOL_INTEGER_TYPE = 23,              /* INTEGER_TYPE  */
  YYSYMBOL_FLOAT_TYPE = 24,                /* FLOAT_TYPE  */
  YYSYMBOL_VOID = 25,                      /* VOID  */
  YYSYMBOL_AND = 26,                       /* AND  */
  YYSYMBOL_OR = 27,                        /* OR  */
  YYSYMBOL_NOT = 28,                       /* NOT  */
  YYSYMBOL_ASSIGN = 29,                    /* ASSIGN  */
  YYSYMBOL_EQ = 30,                        /* EQ  */
  YYSYMBOL_NE = 31,                        /* NE  */
  YYSYMBOL_LE = 32,                        /* LE  */
  YYSYMBOL_GE = 33,                        /* GE  */
  YYSYMBOL_LT = 34,                        /* LT  */
  YYSYMBOL_GT = 35,                        /* GT  */
  YYSYMBOL_ARROW = 36,                     /* ARROW  */
  YYSYMBOL_PLUS = 37,                      /* PLUS  */
  YYSYMBOL_MINUS = 38,                     /* MINUS  */
  YYSYMBOL_MULT = 39,                      /* MULT  */
  YYSYMBOL_DIV = 40,                       /* DIV  */
  YYSYMBOL_LPAREN = 41,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 42,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 43,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 44,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 45,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 46,                  /* RBRACKET  */
  YYSYMBOL_SEMICOLON = 47,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 48,                     /* COMMA  */
  YYSYMBOL_COLON = 49,                     /* COLON  */
  YYSYMBOL_DOT = 50,                       /* DOT  */
  YYSYMBOL_YYACCEPT = 51,                  /* $accept  */
  YYSYMBOL_prog = 52,                      /* prog  */
  YYSYMBOL_classOrImplOrFuncList = 53,     /* classOrImplOrFuncList  */
  YYSYMBOL_classOrImplOrFunc = 54,         /* classOrImplOrFunc  */
  YYSYMBOL_classDecl = 55,                 /* classDecl  */
  YYSYMBOL_isaClause = 56,                 /* isaClause  */
  YYSYMBOL_idList = 57,                    /* idList  */
  YYSYMBOL_idListTail = 58,                /* idListTail  */
  YYSYMBOL_memberDeclList = 59,            /* memberDeclList  */
  YYSYMBOL_memberDecl = 60,                /* memberDecl  */
  YYSYMBOL_implDef = 61,                   /* implDef  */
  YYSYMBOL_funcDefList = 62,               /* funcDefList  */
  YYSYMBOL_funcDef = 63,                   /* funcDef  */
  YYSYMBOL_funcDecl = 64,                  /* funcDecl  */
  YYSYMBOL_funcHead = 65,                  /* funcHead  */
  YYSYMBOL_funcBody = 66,                  /* funcBody  */
  YYSYMBOL_varDeclOrStmtList = 67,         /* varDeclOrStmtList  */
  YYSYMBOL_varDeclOrStmt = 68,             /* varDeclOrStmt  */
  YYSYMBOL_visibility = 69,                /* visibility  */
  YYSYMBOL_attributeDecl = 70,             /* attributeDecl  */
  YYSYMBOL_localVarDecl = 71,              /* localVarDecl  */
  YYSYMBOL_varDecl = 72,                   /* varDecl  */
  YYSYMBOL_arraySizeList = 73,             /* arraySizeList  */
  YYSYMBOL_statement = 74,                 /* statement  */
  YYSYMBOL_assignStat = 75,                /* assignStat  */
  YYSYMBOL_statBlock = 76,                 /* statBlock  */
  YYSYMBOL_statementList = 77,             /* statementList  */
  YYSYMBOL_expr = 78,                      /* expr  */
  YYSYMBOL_relExpr = 79,                   /* relExpr  */
  YYSYMBOL_arithExpr = 80,                 /* arithExpr  */
  YYSYMBOL_arithExprPrime = 81,            /* arithExprPrime  */
  YYSYMBOL_term = 82,                      /* term  */
  YYSYMBOL_termPrime = 83,                 /* termPrime  */
  YYSYMBOL_factor = 84,                    /* factor  */
  YYSYMBOL_sign = 85,                      /* sign  */
  YYSYMBOL_variable = 86,                  /* variable  */
  YYSYMBOL_functionCall = 87,              /* functionCall  */
  YYSYMBOL_indiceList = 88,                /* indiceList  */
  YYSYMBOL_indice = 89,                    /* indice  */
  YYSYMBOL_arraySize = 90,                 /* arraySize  */
  YYSYMBOL_type = 91,                      /* type  */
  YYSYMBOL_returnType = 92,                /* returnType  */
  YYSYMBOL_fParams = 93,                   /* fParams  */
  YYSYMBOL_fParamsTailList = 94,           /* fParamsTailList  */
  YYSYMBOL_fParamsTail = 95,               /* fParamsTail  */
  YYSYMBOL_aParams = 96,                   /* aParams  */
  YYSYMBOL_aParamsTailList = 97,           /* aParamsTailList  */
  YYSYMBOL_aParamsTail = 98,               /* aParamsTail  */
  YYSYMBOL_assignOp = 99,                  /* assignOp  */
  YYSYMBOL_relOp = 100,                    /* relOp  */
  YYSYMBOL_addOp = 101,                    /* addOp  */
  YYSYMBOL_multOp = 102                    /* multOp  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  16
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   201

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  51
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  52
/* YYNRULES -- Number of rules.  */
#define YYNRULES  104
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  199

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   305


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    66,    66,    76,    87,    94,    98,   102,   109,   119,
     123,   130,   145,   157,   164,   178,   185,   189,   196,   207,
     218,   225,   233,   241,   248,   257,   266,   277,   284,   288,
     295,   301,   310,   318,   326,   346,   357,   364,   368,   376,
     383,   389,   395,   401,   409,   419,   425,   429,   437,   448,
     455,   459,   466,   476,   489,   510,   517,   530,   551,   558,
     562,   566,   575,   584,   588,   592,   596,   600,   608,   612,
     619,   629,   659,   670,   704,   711,   715,   722,   726,   730,
     737,   741,   748,   775,   782,   793,   800,   820,   831,   838,
     849,   856,   863,   872,   878,   884,   890,   896,   902,   911,
     917,   923,   932,   938,   944
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INTEGER_LIT",
  "FLOAT_LIT", "ID", "CLASS", "IMPLEMENT", "FUNC", "CONSTRUCTOR", "IF",
  "THEN", "ELSE", "WHILE", "READ", "WRITE", "RETURN", "PUBLIC", "PRIVATE",
  "LOCAL", "ATTRIBUTE", "ISA", "SELF", "INTEGER_TYPE", "FLOAT_TYPE",
  "VOID", "AND", "OR", "NOT", "ASSIGN", "EQ", "NE", "LE", "GE", "LT", "GT",
  "ARROW", "PLUS", "MINUS", "MULT", "DIV", "LPAREN", "RPAREN", "LBRACE",
  "RBRACE", "LBRACKET", "RBRACKET", "SEMICOLON", "COMMA", "COLON", "DOT",
  "$accept", "prog", "classOrImplOrFuncList", "classOrImplOrFunc",
  "classDecl", "isaClause", "idList", "idListTail", "memberDeclList",
  "memberDecl", "implDef", "funcDefList", "funcDef", "funcDecl",
  "funcHead", "funcBody", "varDeclOrStmtList", "varDeclOrStmt",
  "visibility", "attributeDecl", "localVarDecl", "varDecl",
  "arraySizeList", "statement", "assignStat", "statBlock", "statementList",
  "expr", "relExpr", "arithExpr", "arithExprPrime", "term", "termPrime",
  "factor", "sign", "variable", "functionCall", "indiceList", "indice",
  "arraySize", "type", "returnType", "fParams", "fParamsTailList",
  "fParamsTail", "aParams", "aParamsTailList", "aParamsTail", "assignOp",
  "relOp", "addOp", "multOp", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-148)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      96,    26,    33,    49,   -27,    61,  -148,    96,  -148,  -148,
    -148,    22,    67,    47,    69,   106,  -148,  -148,    58,  -148,
     107,    70,    78,   106,    65,    73,     6,    75,    77,    80,
      81,    82,   114,    76,    58,  -148,  -148,    83,    98,    84,
      85,  -148,    89,    88,    78,    86,    34,  -148,    38,    38,
    -148,    90,    38,    38,   120,    38,    38,    87,  -148,  -148,
    -148,  -148,  -148,    38,  -148,   124,  -148,  -148,  -148,    93,
      44,  -148,  -148,   102,  -148,  -148,  -148,    94,  -148,  -148,
      38,  -148,  -148,    38,    92,  -148,    66,    43,    20,    38,
      91,  -148,   100,    97,  -148,   103,    66,   104,    90,   105,
     113,   115,    34,  -148,    85,   101,   114,    89,  -148,   109,
    -148,    25,     9,   110,    94,  -148,   117,    38,  -148,    92,
    -148,  -148,  -148,  -148,  -148,  -148,    38,  -148,  -148,  -148,
    -148,    38,  -148,  -148,  -148,  -148,    38,  -148,   129,  -148,
    -148,   133,    19,   116,   118,   119,    94,  -148,  -148,  -148,
    -148,  -148,  -148,  -148,  -148,   122,  -148,   144,  -148,   110,
    -148,  -148,  -148,  -148,  -148,    43,    20,    37,    19,    12,
    -148,   125,  -148,  -148,  -148,   127,  -148,   111,  -148,  -148,
    -148,    38,  -148,   149,  -148,    79,   132,  -148,  -148,    34,
     135,    19,  -148,  -148,    94,  -148,   131,  -148,  -148
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     0,     0,     0,     0,     2,     4,     5,     6,
       7,     0,    10,     0,     0,    83,     1,     3,    27,    21,
       0,     0,    20,    83,     0,     0,    73,     0,     0,     0,
       0,     0,     0,     0,    27,    28,    29,     0,     0,     0,
      13,     9,    15,     0,    20,     0,     0,    24,    88,     0,
      70,    73,     0,     0,     0,     0,     0,     0,    33,    25,
      26,    37,    92,     0,    43,     0,    11,    30,    31,     0,
       0,    18,    19,     0,    79,    77,    78,    36,    63,    64,
       0,    68,    69,     0,    90,    51,    50,    55,    58,     0,
      59,    60,     0,     0,    72,     0,     0,     0,    73,     0,
       0,     0,     0,    44,    13,     0,     0,    15,    16,     0,
      17,     0,     0,    85,    36,    66,     0,     0,    87,    90,
      93,    94,    97,    98,    95,    96,     0,   101,    99,   100,
      53,     0,   104,   102,   103,    56,     0,    67,     0,    71,
      74,     0,     0,     0,     0,     0,    36,    12,     8,    32,
      14,    22,    81,    80,    23,     0,    76,     0,    82,    85,
      35,    65,    91,    89,    52,    55,    58,    73,     0,     0,
      46,     0,    40,    41,    42,     0,    75,     0,    84,    54,
      57,    88,    61,     0,    47,    49,     0,    39,    34,     0,
       0,     0,    48,    45,    36,    62,     0,    86,    38
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -148,  -148,   155,  -148,  -148,  -148,  -148,    60,    64,  -148,
    -148,   136,     1,  -148,   112,  -148,   145,  -148,  -148,  -148,
    -148,    95,  -109,   -15,  -148,  -147,    -4,   -48,    56,   -43,
      18,    53,    21,   -69,  -148,   -18,   -16,   -50,  -148,  -148,
     -98,  -148,   162,    27,  -148,     7,    71,  -148,  -148,  -148,
    -148,  -148
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     5,     6,     7,     8,    21,    41,    66,    69,   107,
       9,    43,    10,   108,    11,    19,    33,    34,    70,   110,
      35,    58,   113,   170,    37,   171,   186,    84,    85,    86,
     130,    87,   135,    88,    89,    90,    91,    50,    51,   114,
      77,   154,    25,   158,   159,    92,   118,   119,    63,   126,
     131,   136
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      38,    94,    39,    36,   146,   160,    93,   100,   101,    96,
      96,   115,   155,   153,    15,   103,    38,    26,    39,    36,
     137,   183,    27,    44,    26,    28,    29,    30,    31,    27,
      74,    12,    28,    29,    30,    31,    99,   175,    13,    74,
     116,    78,    79,    26,   196,    44,   132,    48,    75,    76,
     152,    49,     3,     4,    14,   156,   184,    75,    76,   133,
     134,    16,   169,    26,   106,    18,    80,   166,    27,   162,
     127,    28,    29,    30,    31,    81,    82,    32,   181,    83,
     128,   129,    49,   164,    26,   197,     3,     4,    20,    27,
      22,   194,    28,    29,    30,    31,   120,   121,   122,   123,
     124,   125,     1,     2,     3,     4,    67,    68,    95,    97,
      23,    24,    40,    42,    46,    47,    52,   182,    53,    57,
      59,    54,    55,    56,    38,    98,    39,    62,    73,   104,
      61,    64,    71,    65,   167,    49,   102,   105,   111,   112,
     117,   138,   139,   140,   168,   141,   142,   143,   148,   177,
      38,    38,    39,    39,   185,   144,   151,   145,   157,   161,
     189,   191,    17,   172,   147,   173,   174,    38,   176,    39,
     185,   150,   187,    38,   188,    39,   193,   195,   198,    60,
      72,   192,   109,   179,   165,    45,   178,   180,   190,     0,
     163,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   149
};

static const yytype_int16 yycheck[] =
{
      18,    51,    18,    18,   102,   114,    49,    55,    56,    52,
      53,    80,     3,   111,    41,    63,    34,     5,    34,    34,
      89,   168,    10,    22,     5,    13,    14,    15,    16,    10,
       5,     5,    13,    14,    15,    16,    54,   146,     5,     5,
      83,     3,     4,     5,   191,    44,    26,    41,    23,    24,
      25,    45,     8,     9,     5,    46,    44,    23,    24,    39,
      40,     0,    43,     5,    20,    43,    28,   136,    10,   117,
      27,    13,    14,    15,    16,    37,    38,    19,    41,    41,
      37,    38,    45,   126,     5,   194,     8,     9,    21,    10,
      43,   189,    13,    14,    15,    16,    30,    31,    32,    33,
      34,    35,     6,     7,     8,     9,    17,    18,    52,    53,
      41,     5,     5,    43,    49,    42,    41,   167,    41,     5,
      44,    41,    41,    41,   142,     5,   142,    29,    42,     5,
      47,    47,    44,    48,     5,    45,    49,    44,    36,    45,
      48,    50,    42,    46,    11,    42,    42,    42,    47,     5,
     168,   169,   168,   169,   169,    42,    47,    42,    48,    42,
      49,    12,     7,    47,   104,    47,    47,   185,    46,   185,
     185,   107,    47,   191,    47,   191,    44,    42,    47,    34,
      44,   185,    70,   165,   131,    23,   159,   166,   181,    -1,
     119,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   106
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     6,     7,     8,     9,    52,    53,    54,    55,    61,
      63,    65,     5,     5,     5,    41,     0,    53,    43,    66,
      21,    56,    43,    41,     5,    93,     5,    10,    13,    14,
      15,    16,    19,    67,    68,    71,    74,    75,    86,    87,
       5,    57,    43,    62,    63,    93,    49,    42,    41,    45,
      88,    89,    41,    41,    41,    41,    41,     5,    72,    44,
      67,    47,    29,    99,    47,    48,    58,    17,    18,    59,
      69,    44,    62,    42,     5,    23,    24,    91,     3,     4,
      28,    37,    38,    41,    78,    79,    80,    82,    84,    85,
      86,    87,    96,    80,    88,    79,    80,    79,     5,    86,
      78,    78,    49,    78,     5,    44,    20,    60,    64,    65,
      70,    36,    45,    73,    90,    84,    80,    48,    97,    98,
      30,    31,    32,    33,    34,    35,   100,    27,    37,    38,
      81,   101,    26,    39,    40,    83,   102,    84,    50,    42,
      46,    42,    42,    42,    42,    42,    91,    58,    47,    72,
      59,    47,    25,    91,    92,     3,    46,    48,    94,    95,
      73,    42,    78,    97,    80,    82,    84,     5,    11,    43,
      74,    76,    47,    47,    47,    73,    46,     5,    94,    81,
      83,    41,    88,    76,    44,    74,    77,    47,    47,    49,
      96,    12,    77,    44,    91,    42,    76,    73,    47
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    51,    52,    53,    53,    54,    54,    54,    55,    56,
      56,    57,    58,    58,    59,    59,    60,    60,    61,    62,
      62,    63,    64,    65,    65,    66,    67,    67,    68,    68,
      69,    69,    70,    71,    72,    73,    73,    74,    74,    74,
      74,    74,    74,    74,    75,    76,    76,    76,    77,    77,
      78,    78,    79,    80,    81,    81,    82,    83,    83,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    85,    85,
      86,    87,    88,    88,    89,    90,    90,    91,    91,    91,
      92,    92,    93,    93,    94,    94,    95,    96,    96,    97,
      97,    98,    99,   100,   100,   100,   100,   100,   100,   101,
     101,   101,   102,   102,   102
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     7,     2,
       0,     2,     3,     0,     3,     0,     1,     1,     5,     2,
       0,     2,     2,     7,     4,     3,     2,     0,     1,     1,
       1,     1,     2,     2,     5,     2,     0,     2,     9,     6,
       5,     5,     5,     2,     3,     3,     1,     2,     2,     0,
       1,     1,     3,     2,     3,     0,     2,     3,     0,     1,
       1,     4,     6,     1,     1,     3,     2,     2,     1,     1,
       2,     4,     2,     0,     3,     3,     2,     1,     1,     1,
       1,     1,     5,     0,     2,     0,     5,     2,     0,     2,
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* prog: classOrImplOrFuncList  */
#line 66 "parser.y"
                          {
        print_derivation("prog → classOrImplOrFuncList");
        printf("Parsing completed successfully!\n");
        root = create_node(NODE_PROG, line_num, col_num);
        add_child(root, (yyvsp[0].node));
        (yyval.node) = root;
    }
#line 1334 "parser.tab.c"
    break;

  case 3: /* classOrImplOrFuncList: classOrImplOrFunc classOrImplOrFuncList  */
#line 76 "parser.y"
                                            {
        print_derivation("classOrImplOrFuncList → classOrImplOrFunc classOrImplOrFuncList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1350 "parser.tab.c"
    break;

  case 4: /* classOrImplOrFuncList: %empty  */
#line 87 "parser.y"
                  {
        print_derivation("classOrImplOrFuncList → ε");
        (yyval.node) = create_node(NODE_EMPTY, line_num, col_num);
    }
#line 1359 "parser.tab.c"
    break;

  case 5: /* classOrImplOrFunc: classDecl  */
#line 94 "parser.y"
              { 
        print_derivation("classOrImplOrFunc → classDecl"); 
        (yyval.node) = (yyvsp[0].node);
    }
#line 1368 "parser.tab.c"
    break;

  case 6: /* classOrImplOrFunc: implDef  */
#line 98 "parser.y"
              { 
        print_derivation("classOrImplOrFunc → implDef"); 
        (yyval.node) = (yyvsp[0].node);
    }
#line 1377 "parser.tab.c"
    break;

  case 7: /* classOrImplOrFunc: funcDef  */
#line 102 "parser.y"
              { 
        print_derivation("classOrImplOrFunc → funcDef"); 
        (yyval.node) = (yyvsp[0].node);
    }
#line 1386 "parser.tab.c"
    break;

  case 8: /* classDecl: CLASS ID isaClause LBRACE memberDeclList RBRACE SEMICOLON  */
#line 109 "parser.y"
                                                              {
        print_derivation("classDecl → class id isaClause { memberDeclList } ;");
        ASTNode *node = create_class_decl_node((yyvsp[-5].strVal), line_num, col_num);
        node->data.class_decl.parent_classes = (yyvsp[-4].node);
        node->data.class_decl.members = (yyvsp[-2].node);
        (yyval.node) = node;
    }
#line 1398 "parser.tab.c"
    break;

  case 9: /* isaClause: ISA idList  */
#line 119 "parser.y"
               { 
        print_derivation("isaClause → isa idList");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1407 "parser.tab.c"
    break;

  case 10: /* isaClause: %empty  */
#line 123 "parser.y"
                  { 
        print_derivation("isaClause → ε");
        (yyval.node) = NULL;
    }
#line 1416 "parser.tab.c"
    break;

  case 11: /* idList: ID idListTail  */
#line 130 "parser.y"
                  { 
        print_derivation("idList → id idListTail");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        ASTNode *id_node = create_variable_node((yyvsp[-1].strVal), line_num, col_num);
        add_child(list, id_node);
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1433 "parser.tab.c"
    break;

  case 12: /* idListTail: COMMA ID idListTail  */
#line 145 "parser.y"
                        { 
        print_derivation("idListTail → , id idListTail");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        ASTNode *id_node = create_variable_node((yyvsp[-1].strVal), line_num, col_num);
        add_child(list, id_node);
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1450 "parser.tab.c"
    break;

  case 13: /* idListTail: %empty  */
#line 157 "parser.y"
                  { 
        print_derivation("idListTail → ε");
        (yyval.node) = NULL;
    }
#line 1459 "parser.tab.c"
    break;

  case 14: /* memberDeclList: visibility memberDecl memberDeclList  */
#line 164 "parser.y"
                                         {
        print_derivation("memberDeclList → visibility memberDecl memberDeclList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        // Set visibility for the member
        if ((yyvsp[-1].node)) {
            add_child(list, (yyvsp[-1].node));
        }
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1478 "parser.tab.c"
    break;

  case 15: /* memberDeclList: %empty  */
#line 178 "parser.y"
                  { 
        print_derivation("memberDeclList → ε");
        (yyval.node) = NULL;
    }
#line 1487 "parser.tab.c"
    break;

  case 16: /* memberDecl: funcDecl  */
#line 185 "parser.y"
             { 
        print_derivation("memberDecl → funcDecl");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1496 "parser.tab.c"
    break;

  case 17: /* memberDecl: attributeDecl  */
#line 189 "parser.y"
                    { 
        print_derivation("memberDecl → attributeDecl");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1505 "parser.tab.c"
    break;

  case 18: /* implDef: IMPLEMENT ID LBRACE funcDefList RBRACE  */
#line 196 "parser.y"
                                           {
        print_derivation("implDef → implement id { funcDefList }");
        ASTNode *node = create_node(NODE_IMPL_DEF, line_num, col_num);
        ASTNode *class_id = create_variable_node((yyvsp[-3].strVal), line_num, col_num);
        add_child(node, class_id);
        if ((yyvsp[-1].node)) add_child(node, (yyvsp[-1].node));
        (yyval.node) = node;
    }
#line 1518 "parser.tab.c"
    break;

  case 19: /* funcDefList: funcDef funcDefList  */
#line 207 "parser.y"
                        { 
        print_derivation("funcDefList → funcDef funcDefList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1534 "parser.tab.c"
    break;

  case 20: /* funcDefList: %empty  */
#line 218 "parser.y"
                  { 
        print_derivation("funcDefList → ε");
        (yyval.node) = NULL;
    }
#line 1543 "parser.tab.c"
    break;

  case 21: /* funcDef: funcHead funcBody  */
#line 225 "parser.y"
                      { 
        print_derivation("funcDef → funcHead funcBody");
        (yyvsp[-1].node)->data.func_def.body = (yyvsp[0].node);
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1553 "parser.tab.c"
    break;

  case 22: /* funcDecl: funcHead SEMICOLON  */
#line 233 "parser.y"
                       { 
        print_derivation("funcDecl → funcHead ;");
        (yyvsp[-1].node)->type = NODE_FUNC_DECL;
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1563 "parser.tab.c"
    break;

  case 23: /* funcHead: FUNC ID LPAREN fParams RPAREN ARROW returnType  */
#line 241 "parser.y"
                                                   {
        print_derivation("funcHead → func id ( fParams ) => returnType");
        ASTNode *node = create_func_def_node((yyvsp[-5].strVal), 0, line_num, col_num);
        node->data.func_def.params = (yyvsp[-3].node);
        node->data.func_def.return_type = (yyvsp[0].node);
        (yyval.node) = node;
    }
#line 1575 "parser.tab.c"
    break;

  case 24: /* funcHead: CONSTRUCTOR LPAREN fParams RPAREN  */
#line 248 "parser.y"
                                        {
        print_derivation("funcHead → constructor ( fParams )");
        ASTNode *node = create_func_def_node("constructor", 1, line_num, col_num);
        node->data.func_def.params = (yyvsp[-1].node);
        (yyval.node) = node;
    }
#line 1586 "parser.tab.c"
    break;

  case 25: /* funcBody: LBRACE varDeclOrStmtList RBRACE  */
#line 257 "parser.y"
                                    {
        print_derivation("funcBody → { varDeclOrStmtList }");
        ASTNode *body = create_node(NODE_STAT_BLOCK, line_num, col_num);
        if ((yyvsp[-1].node)) add_child(body, (yyvsp[-1].node));
        (yyval.node) = body;
    }
#line 1597 "parser.tab.c"
    break;

  case 26: /* varDeclOrStmtList: varDeclOrStmt varDeclOrStmtList  */
#line 266 "parser.y"
                                    {
        print_derivation("varDeclOrStmtList → varDeclOrStmt varDeclOrStmtList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        if ((yyvsp[-1].node)) add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1613 "parser.tab.c"
    break;

  case 27: /* varDeclOrStmtList: %empty  */
#line 277 "parser.y"
                  { 
        print_derivation("varDeclOrStmtList → ε");
        (yyval.node) = NULL;
    }
#line 1622 "parser.tab.c"
    break;

  case 28: /* varDeclOrStmt: localVarDecl  */
#line 284 "parser.y"
                 { 
        print_derivation("varDeclOrStmt → localVarDecl");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1631 "parser.tab.c"
    break;

  case 29: /* varDeclOrStmt: statement  */
#line 288 "parser.y"
                { 
        print_derivation("varDeclOrStmt → statement");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1640 "parser.tab.c"
    break;

  case 30: /* visibility: PUBLIC  */
#line 295 "parser.y"
           { 
        print_derivation("visibility → public");
        ASTNode *node = create_node(NODE_LIST, line_num, col_num);
        node->data.visibility.vis = VIS_PUBLIC;
        (yyval.node) = node;
    }
#line 1651 "parser.tab.c"
    break;

  case 31: /* visibility: PRIVATE  */
#line 301 "parser.y"
              { 
        print_derivation("visibility → private");
        ASTNode *node = create_node(NODE_LIST, line_num, col_num);
        node->data.visibility.vis = VIS_PRIVATE;
        (yyval.node) = node;
    }
#line 1662 "parser.tab.c"
    break;

  case 32: /* attributeDecl: ATTRIBUTE varDecl  */
#line 310 "parser.y"
                      { 
        print_derivation("attributeDecl → attribute varDecl");
        (yyvsp[0].node)->type = NODE_ATTRIBUTE_DECL;
        (yyval.node) = (yyvsp[0].node);
    }
#line 1672 "parser.tab.c"
    break;

  case 33: /* localVarDecl: LOCAL varDecl  */
#line 318 "parser.y"
                  { 
        print_derivation("localVarDecl → local varDecl");
        (yyvsp[0].node)->type = NODE_LOCAL_VAR_DECL;
        (yyval.node) = (yyvsp[0].node);
    }
#line 1682 "parser.tab.c"
    break;

  case 34: /* varDecl: ID COLON type arraySizeList SEMICOLON  */
#line 326 "parser.y"
                                          {
        print_derivation("varDecl → id : type arraySizeList ;");
        DataType var_type = get_type_from_node((yyvsp[-2].node));
        ASTNode *node = create_var_decl_node((yyvsp[-4].strVal), var_type, line_num, col_num);
        
        if (var_type == TYPE_CLASS) {
            node->data.var_decl.class_name = (yyvsp[-2].node);
        }
        
        // Count array dimensions
        if ((yyvsp[-1].node) && (yyvsp[-1].node)->type == NODE_LIST) {
            node->data.var_decl.array_dims = (yyvsp[-1].node)->num_children;
            node->data.var_decl.array_sizes = (yyvsp[-1].node);
        }
        
        (yyval.node) = node;
    }
#line 1704 "parser.tab.c"
    break;

  case 35: /* arraySizeList: arraySize arraySizeList  */
#line 346 "parser.y"
                            { 
        print_derivation("arraySizeList → arraySize arraySizeList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1720 "parser.tab.c"
    break;

  case 36: /* arraySizeList: %empty  */
#line 357 "parser.y"
                  { 
        print_derivation("arraySizeList → ε");
        (yyval.node) = NULL;
    }
#line 1729 "parser.tab.c"
    break;

  case 37: /* statement: assignStat SEMICOLON  */
#line 364 "parser.y"
                         { 
        print_derivation("statement → assignStat ;");
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1738 "parser.tab.c"
    break;

  case 38: /* statement: IF LPAREN relExpr RPAREN THEN statBlock ELSE statBlock SEMICOLON  */
#line 368 "parser.y"
                                                                       {
        print_derivation("statement → if ( relExpr ) then statBlock else statBlock ;");
        ASTNode *node = create_node(NODE_IF_STAT, line_num, col_num);
        node->data.if_stat.condition = (yyvsp[-6].node);
        node->data.if_stat.then_block = (yyvsp[-3].node);
        node->data.if_stat.else_block = (yyvsp[-1].node);
        (yyval.node) = node;
    }
#line 1751 "parser.tab.c"
    break;

  case 39: /* statement: WHILE LPAREN relExpr RPAREN statBlock SEMICOLON  */
#line 376 "parser.y"
                                                      {
        print_derivation("statement → while ( relExpr ) statBlock ;");
        ASTNode *node = create_node(NODE_WHILE_STAT, line_num, col_num);
        node->data.while_stat.condition = (yyvsp[-3].node);
        node->data.while_stat.body = (yyvsp[-1].node);
        (yyval.node) = node;
    }
#line 1763 "parser.tab.c"
    break;

  case 40: /* statement: READ LPAREN variable RPAREN SEMICOLON  */
#line 383 "parser.y"
                                            {
        print_derivation("statement → read ( variable ) ;");
        ASTNode *node = create_node(NODE_READ_STAT, line_num, col_num);
        node->data.read_stat.variable = (yyvsp[-2].node);
        (yyval.node) = node;
    }
#line 1774 "parser.tab.c"
    break;

  case 41: /* statement: WRITE LPAREN expr RPAREN SEMICOLON  */
#line 389 "parser.y"
                                         {
        print_derivation("statement → write ( expr ) ;");
        ASTNode *node = create_node(NODE_WRITE_STAT, line_num, col_num);
        node->data.write_stat.expr = (yyvsp[-2].node);
        (yyval.node) = node;
    }
#line 1785 "parser.tab.c"
    break;

  case 42: /* statement: RETURN LPAREN expr RPAREN SEMICOLON  */
#line 395 "parser.y"
                                          {
        print_derivation("statement → return ( expr ) ;");
        ASTNode *node = create_node(NODE_RETURN_STAT, line_num, col_num);
        node->data.return_stat.expr = (yyvsp[-2].node);
        (yyval.node) = node;
    }
#line 1796 "parser.tab.c"
    break;

  case 43: /* statement: functionCall SEMICOLON  */
#line 401 "parser.y"
                             {
        print_derivation("statement → functionCall ;");
        (yyvsp[-1].node)->type = NODE_FUNC_CALL_STAT;
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1806 "parser.tab.c"
    break;

  case 44: /* assignStat: variable assignOp expr  */
#line 409 "parser.y"
                           { 
        print_derivation("assignStat → variable assignOp expr");
        ASTNode *node = create_node(NODE_ASSIGN_STAT, line_num, col_num);
        node->data.assign_stat.target = (yyvsp[-2].node);
        node->data.assign_stat.value = (yyvsp[0].node);
        (yyval.node) = node;
    }
#line 1818 "parser.tab.c"
    break;

  case 45: /* statBlock: LBRACE statementList RBRACE  */
#line 419 "parser.y"
                                { 
        print_derivation("statBlock → { statementList }");
        ASTNode *block = create_node(NODE_STAT_BLOCK, line_num, col_num);
        if ((yyvsp[-1].node)) add_child(block, (yyvsp[-1].node));
        (yyval.node) = block;
    }
#line 1829 "parser.tab.c"
    break;

  case 46: /* statBlock: statement  */
#line 425 "parser.y"
                { 
        print_derivation("statBlock → statement");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1838 "parser.tab.c"
    break;

  case 47: /* statBlock: LBRACE RBRACE  */
#line 429 "parser.y"
                    { 
        print_derivation("statBlock → { }");
        ASTNode *block = create_node(NODE_STAT_BLOCK, line_num, col_num);
        (yyval.node) = block;
    }
#line 1848 "parser.tab.c"
    break;

  case 48: /* statementList: statement statementList  */
#line 437 "parser.y"
                            { 
        print_derivation("statementList → statement statementList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 1864 "parser.tab.c"
    break;

  case 49: /* statementList: %empty  */
#line 448 "parser.y"
                  { 
        print_derivation("statementList → ε");
        (yyval.node) = NULL;
    }
#line 1873 "parser.tab.c"
    break;

  case 50: /* expr: arithExpr  */
#line 455 "parser.y"
              { 
        print_derivation("expr → arithExpr");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1882 "parser.tab.c"
    break;

  case 51: /* expr: relExpr  */
#line 459 "parser.y"
              { 
        print_derivation("expr → relExpr");
        (yyval.node) = (yyvsp[0].node);
    }
#line 1891 "parser.tab.c"
    break;

  case 52: /* relExpr: arithExpr relOp arithExpr  */
#line 466 "parser.y"
                              { 
        print_derivation("relExpr → arithExpr relOp arithExpr");
        ASTNode *node = create_node(NODE_REL_EXPR, line_num, col_num);
        add_child(node, (yyvsp[-2].node));
        add_child(node, (yyvsp[0].node));
        (yyval.node) = node;
    }
#line 1903 "parser.tab.c"
    break;

  case 53: /* arithExpr: term arithExprPrime  */
#line 476 "parser.y"
                        { 
        print_derivation("arithExpr → term arithExprPrime");
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_BINARY_OP) {
            (yyvsp[0].node)->data.binary_op.left = (yyvsp[-1].node);
            add_child((yyvsp[0].node), (yyvsp[-1].node));
            (yyval.node) = (yyvsp[0].node);
        } else {
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1918 "parser.tab.c"
    break;

  case 54: /* arithExprPrime: addOp term arithExprPrime  */
#line 489 "parser.y"
                              { 
        print_derivation("arithExprPrime → addOp term arithExprPrime");
        // Create binary operation node
        OperatorType op = OP_ADD;  // Default
        if ((yyvsp[-2].node)->type == NODE_BINARY_OP) {
            op = (yyvsp[-2].node)->data.binary_op.op;
        }
        
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = op;
        node->data.binary_op.right = (yyvsp[-1].node);
        add_child(node, (yyvsp[-1].node));
        
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_BINARY_OP) {
            (yyvsp[0].node)->data.binary_op.left = node;
            add_child((yyvsp[0].node), node);
            (yyval.node) = (yyvsp[0].node);
        } else {
            (yyval.node) = node;
        }
    }
#line 1944 "parser.tab.c"
    break;

  case 55: /* arithExprPrime: %empty  */
#line 510 "parser.y"
                  { 
        print_derivation("arithExprPrime → ε");
        (yyval.node) = NULL;
    }
#line 1953 "parser.tab.c"
    break;

  case 56: /* term: factor termPrime  */
#line 517 "parser.y"
                     { 
        print_derivation("term → factor termPrime");
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_BINARY_OP) {
            (yyvsp[0].node)->data.binary_op.left = (yyvsp[-1].node);
            add_child((yyvsp[0].node), (yyvsp[-1].node));
            (yyval.node) = (yyvsp[0].node);
        } else {
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1968 "parser.tab.c"
    break;

  case 57: /* termPrime: multOp factor termPrime  */
#line 530 "parser.y"
                            { 
        print_derivation("termPrime → multOp factor termPrime");
        // Create binary operation node
        OperatorType op = OP_MULT;  // Default
        if ((yyvsp[-2].node)->type == NODE_BINARY_OP) {
            op = (yyvsp[-2].node)->data.binary_op.op;
        }
        
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = op;
        node->data.binary_op.right = (yyvsp[-1].node);
        add_child(node, (yyvsp[-1].node));
        
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_BINARY_OP) {
            (yyvsp[0].node)->data.binary_op.left = node;
            add_child((yyvsp[0].node), node);
            (yyval.node) = (yyvsp[0].node);
        } else {
            (yyval.node) = node;
        }
    }
#line 1994 "parser.tab.c"
    break;

  case 58: /* termPrime: %empty  */
#line 551 "parser.y"
                  { 
        print_derivation("termPrime → ε");
        (yyval.node) = NULL;
    }
#line 2003 "parser.tab.c"
    break;

  case 59: /* factor: variable  */
#line 558 "parser.y"
             { 
        print_derivation("factor → variable");
        (yyval.node) = (yyvsp[0].node);
    }
#line 2012 "parser.tab.c"
    break;

  case 60: /* factor: functionCall  */
#line 562 "parser.y"
                   { 
        print_derivation("factor → functionCall");
        (yyval.node) = (yyvsp[0].node);
    }
#line 2021 "parser.tab.c"
    break;

  case 61: /* factor: variable DOT ID indiceList  */
#line 566 "parser.y"
                                 {
        print_derivation("factor → variable.id indiceList");
        ASTNode *node = create_variable_node((yyvsp[-1].strVal), line_num, col_num);
        node->data.variable.indices = (yyvsp[0].node);
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-3].node));
        node->data.variable.member_access = list;
        (yyval.node) = node;
    }
#line 2035 "parser.tab.c"
    break;

  case 62: /* factor: variable DOT ID LPAREN aParams RPAREN  */
#line 575 "parser.y"
                                            {
        print_derivation("factor → variable.id ( aParams )");
        ASTNode *node = create_func_call_node((yyvsp[-3].strVal), line_num, col_num);
        node->data.func_call.args = (yyvsp[-1].node);
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-5].node));
        node->data.func_call.object = list;
        (yyval.node) = node;
    }
#line 2049 "parser.tab.c"
    break;

  case 63: /* factor: INTEGER_LIT  */
#line 584 "parser.y"
                  { 
        print_derivation("factor → intLit");
        (yyval.node) = create_int_lit_node((yyvsp[0].intVal), line_num, col_num);
    }
#line 2058 "parser.tab.c"
    break;

  case 64: /* factor: FLOAT_LIT  */
#line 588 "parser.y"
                { 
        print_derivation("factor → floatLit");
        (yyval.node) = create_float_lit_node((yyvsp[0].floatVal), line_num, col_num);
    }
#line 2067 "parser.tab.c"
    break;

  case 65: /* factor: LPAREN arithExpr RPAREN  */
#line 592 "parser.y"
                              { 
        print_derivation("factor → ( arithExpr )");
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2076 "parser.tab.c"
    break;

  case 66: /* factor: NOT factor  */
#line 596 "parser.y"
                 { 
        print_derivation("factor → not factor");
        (yyval.node) = create_unary_op_node(OP_NOT, (yyvsp[0].node), line_num, col_num);
    }
#line 2085 "parser.tab.c"
    break;

  case 67: /* factor: sign factor  */
#line 600 "parser.y"
                  { 
        print_derivation("factor → sign factor");
        OperatorType op = ((yyvsp[-1].node)->data.unary_op.op == OP_PLUS_SIGN) ? OP_PLUS_SIGN : OP_MINUS_SIGN;
        (yyval.node) = create_unary_op_node(op, (yyvsp[0].node), line_num, col_num);
    }
#line 2095 "parser.tab.c"
    break;

  case 68: /* sign: PLUS  */
#line 608 "parser.y"
         { 
        print_derivation("sign → +");
        (yyval.node) = create_unary_op_node(OP_PLUS_SIGN, NULL, line_num, col_num);
    }
#line 2104 "parser.tab.c"
    break;

  case 69: /* sign: MINUS  */
#line 612 "parser.y"
            { 
        print_derivation("sign → -");
        (yyval.node) = create_unary_op_node(OP_MINUS_SIGN, NULL, line_num, col_num);
    }
#line 2113 "parser.tab.c"
    break;

  case 70: /* variable: ID indiceList  */
#line 619 "parser.y"
                  { 
        print_derivation("variable → id indiceList");
        ASTNode *node = create_variable_node((yyvsp[-1].strVal), line_num, col_num);
        node->data.variable.indices = (yyvsp[0].node);
        node->data.variable.member_access = NULL;
        (yyval.node) = node;
    }
#line 2125 "parser.tab.c"
    break;

  case 71: /* functionCall: ID LPAREN aParams RPAREN  */
#line 629 "parser.y"
                             {
        print_derivation("functionCall → id ( aParams )");
        ASTNode *node = create_func_call_node((yyvsp[-3].strVal), line_num, col_num);
        node->data.func_call.args = (yyvsp[-1].node);
        node->data.func_call.object = NULL;
        (yyval.node) = node;
    }
#line 2137 "parser.tab.c"
    break;

  case 72: /* indiceList: indice indiceList  */
#line 659 "parser.y"
                      { 
        print_derivation("indiceList → indice indiceList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 2153 "parser.tab.c"
    break;

  case 73: /* indiceList: %empty  */
#line 670 "parser.y"
                  { 
        print_derivation("indiceList → ε");
        (yyval.node) = NULL;
    }
#line 2162 "parser.tab.c"
    break;

  case 74: /* indice: LBRACKET arithExpr RBRACKET  */
#line 704 "parser.y"
                                { 
        print_derivation("indice → [ arithExpr ]");
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2171 "parser.tab.c"
    break;

  case 75: /* arraySize: LBRACKET INTEGER_LIT RBRACKET  */
#line 711 "parser.y"
                                  { 
        print_derivation("arraySize → [ intLit ]");
        (yyval.node) = create_int_lit_node((yyvsp[-1].intVal), line_num, col_num);
    }
#line 2180 "parser.tab.c"
    break;

  case 76: /* arraySize: LBRACKET RBRACKET  */
#line 715 "parser.y"
                        { 
        print_derivation("arraySize → [ ]");
        (yyval.node) = create_int_lit_node(-1, line_num, col_num);  // -1 indicates empty
    }
#line 2189 "parser.tab.c"
    break;

  case 77: /* type: INTEGER_TYPE  */
#line 722 "parser.y"
                 { 
        print_derivation("type → integer");
        (yyval.node) = create_type_node(TYPE_INTEGER, NULL, line_num, col_num);
    }
#line 2198 "parser.tab.c"
    break;

  case 78: /* type: FLOAT_TYPE  */
#line 726 "parser.y"
                 { 
        print_derivation("type → float");
        (yyval.node) = create_type_node(TYPE_FLOAT, NULL, line_num, col_num);
    }
#line 2207 "parser.tab.c"
    break;

  case 79: /* type: ID  */
#line 730 "parser.y"
         { 
        print_derivation("type → id");
        (yyval.node) = create_type_node(TYPE_CLASS, (yyvsp[0].strVal), line_num, col_num);
    }
#line 2216 "parser.tab.c"
    break;

  case 80: /* returnType: type  */
#line 737 "parser.y"
         { 
        print_derivation("returnType → type");
        (yyval.node) = (yyvsp[0].node);
    }
#line 2225 "parser.tab.c"
    break;

  case 81: /* returnType: VOID  */
#line 741 "parser.y"
           { 
        print_derivation("returnType → void");
        (yyval.node) = create_type_node(TYPE_VOID, NULL, line_num, col_num);
    }
#line 2234 "parser.tab.c"
    break;

  case 82: /* fParams: ID COLON type arraySizeList fParamsTailList  */
#line 748 "parser.y"
                                                {
        print_derivation("fParams → id : type arraySizeList fParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        
        DataType param_type = get_type_from_node((yyvsp[-2].node));
        ASTNode *param = create_var_decl_node((yyvsp[-4].strVal), param_type, line_num, col_num);
        param->type = NODE_PARAM_DECL;
        
        if (param_type == TYPE_CLASS) {
            param->data.var_decl.class_name = (yyvsp[-2].node);
        }
        
        if ((yyvsp[-1].node) && (yyvsp[-1].node)->type == NODE_LIST) {
            param->data.var_decl.array_dims = (yyvsp[-1].node)->num_children;
            param->data.var_decl.array_sizes = (yyvsp[-1].node);
        }
        
        add_child(list, param);
        
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        
        (yyval.node) = list;
    }
#line 2266 "parser.tab.c"
    break;

  case 83: /* fParams: %empty  */
#line 775 "parser.y"
                  { 
        print_derivation("fParams → ε");
        (yyval.node) = NULL;
    }
#line 2275 "parser.tab.c"
    break;

  case 84: /* fParamsTailList: fParamsTail fParamsTailList  */
#line 782 "parser.y"
                                {
        print_derivation("fParamsTailList → fParamsTail fParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 2291 "parser.tab.c"
    break;

  case 85: /* fParamsTailList: %empty  */
#line 793 "parser.y"
                  { 
        print_derivation("fParamsTailList → ε");
        (yyval.node) = NULL;
    }
#line 2300 "parser.tab.c"
    break;

  case 86: /* fParamsTail: COMMA ID COLON type arraySizeList  */
#line 800 "parser.y"
                                      {
        print_derivation("fParamsTail → , id : type arraySizeList");
        DataType param_type = get_type_from_node((yyvsp[-1].node));
        ASTNode *param = create_var_decl_node((yyvsp[-3].strVal), param_type, line_num, col_num);
        param->type = NODE_PARAM_DECL;
        
        if (param_type == TYPE_CLASS) {
            param->data.var_decl.class_name = (yyvsp[-1].node);
        }
        
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            param->data.var_decl.array_dims = (yyvsp[0].node)->num_children;
            param->data.var_decl.array_sizes = (yyvsp[0].node);
        }
        
        (yyval.node) = param;
    }
#line 2322 "parser.tab.c"
    break;

  case 87: /* aParams: expr aParamsTailList  */
#line 820 "parser.y"
                         { 
        print_derivation("aParams → expr aParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 2338 "parser.tab.c"
    break;

  case 88: /* aParams: %empty  */
#line 831 "parser.y"
                  { 
        print_derivation("aParams → ε");
        (yyval.node) = NULL;
    }
#line 2347 "parser.tab.c"
    break;

  case 89: /* aParamsTailList: aParamsTail aParamsTailList  */
#line 838 "parser.y"
                                {
        print_derivation("aParamsTailList → aParamsTail aParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, (yyvsp[-1].node));
        if ((yyvsp[0].node) && (yyvsp[0].node)->type == NODE_LIST) {
            for (int i = 0; i < (yyvsp[0].node)->num_children; i++) {
                add_child(list, (yyvsp[0].node)->children[i]);
            }
        }
        (yyval.node) = list;
    }
#line 2363 "parser.tab.c"
    break;

  case 90: /* aParamsTailList: %empty  */
#line 849 "parser.y"
                  { 
        print_derivation("aParamsTailList → ε");
        (yyval.node) = NULL;
    }
#line 2372 "parser.tab.c"
    break;

  case 91: /* aParamsTail: COMMA expr  */
#line 856 "parser.y"
               { 
        print_derivation("aParamsTail → , expr");
        (yyval.node) = (yyvsp[0].node);
    }
#line 2381 "parser.tab.c"
    break;

  case 92: /* assignOp: ASSIGN  */
#line 863 "parser.y"
           { 
        print_derivation("assignOp → :=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_ASSIGN;
        (yyval.node) = node;
    }
#line 2392 "parser.tab.c"
    break;

  case 93: /* relOp: EQ  */
#line 872 "parser.y"
       { 
        print_derivation("relOp → ==");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_EQ;
        (yyval.node) = node;
    }
#line 2403 "parser.tab.c"
    break;

  case 94: /* relOp: NE  */
#line 878 "parser.y"
         { 
        print_derivation("relOp → <>");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_NE;
        (yyval.node) = node;
    }
#line 2414 "parser.tab.c"
    break;

  case 95: /* relOp: LT  */
#line 884 "parser.y"
         { 
        print_derivation("relOp → <");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_LT;
        (yyval.node) = node;
    }
#line 2425 "parser.tab.c"
    break;

  case 96: /* relOp: GT  */
#line 890 "parser.y"
         { 
        print_derivation("relOp → >");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_GT;
        (yyval.node) = node;
    }
#line 2436 "parser.tab.c"
    break;

  case 97: /* relOp: LE  */
#line 896 "parser.y"
         { 
        print_derivation("relOp → <=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_LE;
        (yyval.node) = node;
    }
#line 2447 "parser.tab.c"
    break;

  case 98: /* relOp: GE  */
#line 902 "parser.y"
         { 
        print_derivation("relOp → >=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_GE;
        (yyval.node) = node;
    }
#line 2458 "parser.tab.c"
    break;

  case 99: /* addOp: PLUS  */
#line 911 "parser.y"
         { 
        print_derivation("addOp → +");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_ADD;
        (yyval.node) = node;
    }
#line 2469 "parser.tab.c"
    break;

  case 100: /* addOp: MINUS  */
#line 917 "parser.y"
            { 
        print_derivation("addOp → -");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_SUB;
        (yyval.node) = node;
    }
#line 2480 "parser.tab.c"
    break;

  case 101: /* addOp: OR  */
#line 923 "parser.y"
         { 
        print_derivation("addOp → or");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_OR;
        (yyval.node) = node;
    }
#line 2491 "parser.tab.c"
    break;

  case 102: /* multOp: MULT  */
#line 932 "parser.y"
         { 
        print_derivation("multOp → *");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_MULT;
        (yyval.node) = node;
    }
#line 2502 "parser.tab.c"
    break;

  case 103: /* multOp: DIV  */
#line 938 "parser.y"
          { 
        print_derivation("multOp → /");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_DIV;
        (yyval.node) = node;
    }
#line 2513 "parser.tab.c"
    break;

  case 104: /* multOp: AND  */
#line 944 "parser.y"
          { 
        print_derivation("multOp → and");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_AND;
        (yyval.node) = node;
    }
#line 2524 "parser.tab.c"
    break;


#line 2528 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 952 "parser.y"


void yyerror(const char *s) {
    fprintf(stderr, "SYNTAX ERROR at line %d, column %d: %s\n", line_num, col_num, s);
    syntax_error_recovery();
}

void print_derivation(const char *rule) {
    fprintf(derivation_file, "Step %d: %s\n", derivation_step++, rule);
    fflush(derivation_file);
}

void syntax_error_recovery() {
    int token;
    fprintf(stderr, "Attempting error recovery...\n");
    do {
        token = yylex();
    } while (token != SEMICOLON && token != RBRACE && token != 0);
    if (token != 0) {
        fprintf(stderr, "Recovery successful, continuing from token at line %d\n", line_num);
    }
}

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Error opening input file");
            return 1;
        }
    }
    
    derivation_file = fopen("derivation.txt", "w");
    if (!derivation_file) {
        perror("Error creating derivation file");
        return 1;
    }
    
    ast_file = fopen("ast_output.txt", "w");
    if (!ast_file) {
        perror("Error creating AST file");
        return 1;
    }
    
    printf("Starting syntax analysis...\n");
    fprintf(derivation_file, "Derivation Steps:\n");
    fprintf(derivation_file, "================\n");
    
    // Initialize semantic analyzer
    init_semantic_analyzer();
    
    int result = yyparse();
    
    fclose(derivation_file);
    
    if (result == 0 && root) {
        printf("Program parsed successfully!\n");
        printf("Derivation written to derivation.txt\n");
        
        // Print AST
        printf("\nGenerating Abstract Syntax Tree...\n");
        fprintf(ast_file, "ABSTRACT SYNTAX TREE\n");
        fprintf(ast_file, "====================\n\n");
        print_ast(root, 0, ast_file);
        printf("AST written to ast_output.txt\n");
        
        // Perform semantic analysis
        printf("\n");
        if (analyze_program(root)) {
            printf("\nSemantic analysis completed successfully!\n");
            
            // ========== ADD CODE GENERATION HERE ==========
            printf("\nGenerating code...\n");
            init_codegen("generated_code.txt");
            generate_code(root);
            cleanup_codegen();
            printf("Code generation completed!\n");
            printf("Generated code written to generated_code.txt\n");
            // ============================================
            
        } else {
            printf("\nSemantic analysis completed with errors.\n");
            printf("Skipping code generation due to semantic errors.\n");
        }
        
        printf("Semantic errors/warnings written to semantic_errors.txt\n");
        
        // Cleanup
        free_ast(root);
    } else {
        printf("Parsing failed due to syntax errors.\n");
    }
    
    fclose(ast_file);
    if (yyin != stdin) fclose(yyin);
    
    cleanup_semantic_analyzer();
    
    return result;
}
