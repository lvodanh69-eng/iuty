## iuty - just a scripting language

### namespace
- iuty:: - public API for use
- iutyi:: - iuty internal namespace
- iutyb:: - iuty base namespace

### pipeline 
- lexer(source) -> (tokens)
- parser(tokens) -> (ast)
- checking(ast)
- compiler(ast) -> (runtime IR)
- VM execute(runtime IR)