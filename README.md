# Minishell

## Project Status

**Currently Implemented:**
- Tokenization & Lexical Analysis
- Parsing & Syntax Validation
- Environment Variable Management
- Variable Expansion (`$VAR`, `$?`, `${VAR}`)
- Quote Handling (single & double)
- Redirection Parsing (`<`, `>`, `>>`, `<<`)
- Pipeline Structure (`|`)
- Built-in Command Detection
- Debug Output Functions

**To Be Implemented:**
- Command Execution Engine
- Heredoc Implementation (they have to be done in a fork, believe me, i tried without)
- Built-in Commands Execution (no fork if single command)
- Pipeline Execution
- Signal Handling
- Exit Code Management

---

## Architecture Overview

### 1. Tokenization
The tokenizer breaks input into tokens while handling:
- Quote contexts (single/double quotes)
- Variable expansion in appropriate contexts
- Metacharacter detection (`|`, `<`, `>`)
- Heredoc delimiter recognition (`<<`)

**Key Features:**
- Context-aware parsing (quotes prevent expansion in single quotes, if unclosed quote make one single token from that starting quote)
- Dynamic buffer management (8KB token buffer <- maybe a bad idea, will look into it)
- Special variable expansion (`$?` for exit codes)

### 2. Parsing
Transforms token stream into command structures:
- Validates syntax (pipes, redirections)
- Groups tokens into command nodes
- Links commands in pipeline chains
- Identifies and flags built-in commands

**Command Structure:**
```c
typedef struct s_command_list {
    char      **args;        // Command arguments
    char      *infile;       // Input file/heredoc delimiter
    char      **outfile;     // Output files (can be multiple check out bash behaviour on cat > outfile1 > outfile2 > outfile3)
    int       *write_mode;   // O_CREAT | O_WRONLY | (O_TRUNC or O_APPEND)
    int       is_heredoc;    // Flag for << input
    char      *cmd_path;     // Resolved command path
    t_builtin builtin;       // Built-in command type
    struct s_command_list *next;  // Next command in pipeline
} t_cmd;
```

### 3. Environment Management
Custom environment variable implementation:
- Linked list structure for dynamic management
- Support for shell parameters vs exported variables
- Getter: `get_env_var` Setter: `set_env_var` / `unset_env_var`
- Integration with variable expansion system

### 4. Memory Management
Robust allocation wrappers and cleanup:
- Safe wrappers for all allocation functions
- Centralized error handling
- For every new thing allocated in data, create a `clean_thing` in cleanup and add that `clean_thing` to clean all data, always exit with `exit_with_error`
- Complete cleanup on exit or error

## Built-in Commands

**Currently Detected (Not Yet Executed):**
- `null` - when commands are null we just set them as this. (does nothing)
- `echo` - with `-n` flag support
- `cd` - change directory
- `pwd` - print working directory
- `export` - set environment variables
- `unset` - remove environment variables
- `env` - display environment
- `exit` - exit shell

## Debug Mode

Custom readline implementation (no library dependency and no leaks, but wonky functionality with arrow keys)

## Compilation

```bash
# Standard compilation
make

# Debug mode
make debug

# Clean
make fclean
make dclean
```

**Dependencies:**
- `libft` 
- `readline` library (production mode)

## Executor Implementation

### Required Components:

1. **Init exec struct**
   - Count the amount of commands
   - Save a copy of original stdin and out
   - Alloc commands number - 1 pipes and initialize them
   - Alloc commands number pids
   - Split path env variable to get paths array
   - Handle heredocs

2. **Heredoc Handler**
   - Check all commands for `is_heredoc` flag
   - If command is heredoc then instead of the filename the field `cmd->infile` contains the delimiter string
   - If the string is quoted the user input into the heredoc file won't expand shell variables (remember to remove the quotes from the delimiter when checking for it!)
   - If the string is not quoted the user input into the heredoc will be expanded (you can input into `get_env_var` "name" any string starting with a valid varname character, alphanumeric or "_" and `get_env_var` will stop reading when the name ends. example: `get_env_var("VARNAME")` will return VARNAME variable, `get_env_var("VARNAME=varvalue")` or `"VARNAME$OTHERVAR part of a bigger string"` will work just the same, the function stops reading the name when it finds an invalid character and looks for the name it has found so far.)

3. **Process Management**
   - If single command and command is a builtin run it inside the main process
   - Else fork all the commands
   - Close all pipes
   - Catch last pid exit code (or exit signal in case a signal ended it)
   - Restore original stdin and out
   - Free exec data

4. **File Descriptor Management**
   - Handle multiple redirections
   - Proper cleanup after execution
   - Error handling for file operations (cannot use `exit_with_error` when builtin is only command)