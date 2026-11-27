/** X(input, entry, type, binary_priority, rassoc)
 * type : deli : deliminated (for structural)
 *       bin  : binary (a * b)
 *       pre  : prefix (*a)
 *       pos  : posfix (a*)
 *       una  : prefix or posfix (a* or *a)
 *       bin_pre : binary or prefix (a * b or *a)
 *       bin_pos : binary or posfix (a * b or a*)
 *       bin_una : binary or prefix or posfix (a * b or *a or a*)

 * assoc: true  : right-associative
 *        false : auto (operator = left, keyword = none)
 */

#define SYMBOL_DEF \
  X("const"    , const     , deli    , 0 , false) \
  X("mut"      , mut       , deli    , 0 , false) \
  X("while"    , while     , deli    , 0 , false) \
  X("if"       , if        , deli    , 0 , false) \
  X("else"     , else      , deli    , 0 , false) \
  X("continue" , continue  , deli    , 0 , false) \
  X("break"    , break     , deli    , 0 , false) \
  X("true"     , true      , deli    , 0 , false) \
  X("false"    , false     , deli    , 0 , false) \
  X("valueof"  , valueof   , pre     , 0 , false) \
  X("copy"     , copy      , pre     , 0 , false) \
  X("move"     , move      , pre     , 0 , false) \
  X("("        , lparen    , deli    , 0 , false) \
  X(")"        , rparen    , deli    , 0 , false) \
  X("["        , lbrack    , deli    , 0 , false) \
  X("]"        , rbrack    , deli    , 0 , false) \
  X("{"        , lbrace    , deli    , 0 , false) \
  X("}"        , rbrace    , deli    , 0 , false) \
  X(";"        , semicolon , deli    , 0 , false) \
  X(":"        , colon     , deli    , 0 , false) \
  X("?"        , question  , deli    , 0 , false) \
  X("->"       , arrow     , deli    , 0 , false) \
  X("++"       , incr      , una     , 0 , false) \
  X("--"       , decr      , una     , 0 , false) \
  X("~"        , bit_not   , pre     , 0 , false) \
  X("!"        , not       , pre     , 0 , false) \
  X("."        , dot       , bin     , 18, false) \
  X("::"       , scope     , bin     , 18, false) \
  X("**"       , pow       , bin     , 16, true ) \
  X("*"        , mul       , bin     , 14, false) \
  X("/"        , div       , bin     , 14, false) \
  X("%"        , mod       , bin     , 14, false) \
  X("+"        , plus      , bin_pre , 12, false) \
  X("-"        , minus     , bin_pre , 12, false) \
  X(">>"       , rshift    , bin     , 11, false) \
  X("<<"       , lshift    , bin     , 11, false) \
  X("&"        , bit_and   , bin     , 10, false) \
  X("^"        , bit_xor   , bin     , 9 , false) \
  X("|"        , bit_or    , bin     , 8 , false) \
  X(">"        , larger    , bin     , 7 , false) \
  X("<"        , smaller   , bin     , 7 , false) \
  X(">="       , larger_eq , bin     , 7 , false) \
  X("<="       , smaller_eq, bin     , 7 , false) \
  X("in"       , in        , bin     , 7 , false) \
  X("=="       , equal     , bin     , 6 , false) \
  X("!="       , not_eq    , bin     , 6 , false) \
  X("&&"       , and       , bin     , 5 , false) \
  X("||"       , or        , bin     , 4 , false) \
  X("="        , assign    , bin     , 2 , true ) \
  X(","        , comma     , bin     , 1 , false)