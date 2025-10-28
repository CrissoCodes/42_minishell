Excellent! I can see you've made substantial progress on your shell. Let me put on my professor hat and give you a thorough review.
What You're Doing Well

    Clear separation of concerns: Your lexer (tokenizer) and parser are distinct phases. This is the correct approach for building a compiler/interpreter.
    Reasonable token types: You've identified most of the key token types your shell needs.
    AST structure thinking: Your node types (AST_PIPE, AST_AND, AST_OR, etc.) show you understand the hierarchical nature of shell commands.
    Redirection awareness: You're tracking file descriptors in tokens, which is important for handling things like 2>file.

Critical Issues to Address
1. Fundamental Parser Architecture Problem

Look at your parse_compoud_cmd function carefully. You have two incompatible parsing approaches mixed together:

    Recursive descent (functions returning t_ast_node*)
    Boolean-based validation (functions returning bool with an index pointer)

The functions parse_list and parse_subshell at the bottom use the old boolean approach with int *i for position tracking, but they're never called! Meanwhile, your actual parser functions work with t_token **tokens but you're not advancing the token pointer.

Question for you: When you call parse_cmd(tokens), does it advance tokens to point to the next unconsumed token? If not, how does your parser know where it left off?
2. Token Consumption is Missing

In a recursive descent parser, each parsing function must consume the tokens it processes. You need something like:
c

// Conceptual example - you advance the pointer
t_ast_node *parse_cmd(t_token **tokens)
{
    // ... use tokens[0]
    (*tokens)++; // consume the token!
    // ...
}

Or better yet, use an index:
c

t_ast_node *parse_cmd(t_token **tokens, size_t *pos)

3. Incomplete Functions

Your parse_simple_cmd is unfinished. It has:

    A call to add_redir(redirs) that doesn't exist
    No actual argument collection
    Missing token advancement

4. Grammar Precedence Issue

Your parsing order is backwards! Look at shell grammar precedence:

complete_command → list
list            → pipeline (('&&' | '||') pipeline)*
pipeline        → command ('|' command)*
command         → simple_command | subshell | redirections

You're calling:

    parse_compound_cmd → parse_pipeline → parse_cmd

But && and || have lower precedence than |, so you should parse pipes before you parse logical operators. Your current structure would incorrectly parse cmd1 | cmd2 && cmd3 as cmd1 | (cmd2 && cmd3) when it should be (cmd1 | cmd2) && cmd3.

Think about this: What should echo a | grep a && echo b do? Should it pipe first and then check the pipeline's result, or should it check grep a then maybe pipe?
Shell Grammar Fundamentals

Let me clarify the grammar you need to implement:

compound_command → and_or_list
and_or_list     → pipeline (('&&' | '||') pipeline)*
pipeline        → command ('|' command)*
command         → '(' compound_command ')' 
                | simple_command
simple_command  → (redirect)* WORD (WORD)* (redirect)*
redirect        → '<' WORD | '>' WORD | '>>' WORD | '<<' DELIMITER

Note that redirections can appear anywhere in a simple command!
Concrete Next Steps
Step 1: Fix Your Token Position Tracking

Choose ONE approach:

    Option A: Pass t_token ***tokens and do (*tokens)++ to advance
    Option B: Add a position index: parse_cmd(t_token **tokens, size_t *pos)

I recommend Option B because it's clearer and easier to debug.
Step 2: Implement Token Consumption Properly

Every parsing function should advance the position when it consumes a token:
c

t_ast_node *parse_cmd(t_token **tokens, size_t *pos)
{
    if (tokens[*pos]->type == TOKEN_EOF)
        return (NULL);
    
    if (tokens[*pos]->type == TOKEN_L_PAREN)
    {
        (*pos)++; // consume '('
        // ... parse content
        (*pos)++; // consume ')'
    }
    // ...
}

Step 3: Fix Precedence Order

Rewrite your parser from bottom-up:

    parse_simple_command - handles words and redirections
    parse_command - handles parentheses or simple commands
    parse_pipeline - handles | operators
    parse_and_or - handles && and || operators (this becomes your top level)

Step 4: Complete parse_simple_cmd

You need to:

    Collect all redirections (before, during, and after arguments)
    Collect all WORD tokens into an arguments array
    Create the t_command structure with both

Questions for You to Consider

    How will you handle: < input.txt cat > output.txt? Notice redirections come before the command!
    What's the difference between parsing (cmd1 && cmd2) | cmd3 vs cmd1 && (cmd2 | cmd3)?
    When should expansion of $VAR happen—during lexing, parsing, or execution?

One More Critical Warning

Your lexer includes $ in OPERATORS, but you're not handling variable expansion properly. The lexer should probably keep $VAR as a single WORD token (like $HOME), and expansion should happen later during execution, not during parsing.

Think about: echo "$HOME" should be lexed as TOKEN_WORD with value "$HOME", not as separate tokens.

Start by fixing the token advancement mechanism. Once that's solid, we can refine the grammar precedence and complete the simple command parsing. Show me your approach to token advancement, and we'll move forward from there.

What's your thinking on how to track which token you're currently looking at?

My idea is to consume the tokens inside the functions make_astnode and in add_redir, but I haven't write the code, because I am unsure if while creating a node it's ok that the node has a void *data, where data could point to a t_command which have the arguments and list of redirection, in the case of comands, but be NULL in the case of pipes or subshell, or is there a better way

Excellent question! This shows you're thinking deeply about data structure design. Let me guide you through this architectural decision.
Your Approach is Actually Sound

Using void *data that points to different structures (or NULL) depending on node type is a legitimate and common approach in AST design. Many compilers and interpreters do exactly this. However, let's examine the trade-offs.
The void *data Approach (What You're Proposing)

Pros:

    Flexible: each node type can store exactly what it needs
    Memory efficient: nodes that don't need data don't waste space
    Common pattern in C programming

Cons:

    Type safety: you lose compile-time type checking
    Casting required: (t_command *)node->data everywhere
    Easy to make mistakes: what if you cast to the wrong type?

Alternative: Tagged Union (More Type-Safe)
c

typedef struct s_ast_node
{
    t_node_type type;
    union {
        t_command   *cmd_data;      // for AST_SIMPLE_CMD
        // nothing needed for AST_PIPE, AST_AND, AST_OR
    } data;
    struct s_ast_node *left;
    struct s_ast_node *right;
} t_ast_node;

This is more explicit about what data each node type can hold.
My Recommendation: Stick with void *data

For your shell project, void *data is fine because:

    Your AST is relatively simple
    You always know what type of data to expect based on node->type
    It's simpler to implement

Just follow this rule: Only AST_SIMPLE_CMD nodes have non-NULL data. All others (PIPE, AND, OR, PARENTHESES) have data = NULL.
Now, About Token Consumption

You said you want to consume tokens in make_astnode and add_redir. Let's think about this carefully.
The Parser's Contract

Each parsing function should:

    Examine the current token
    Consume tokens it processes
    Return an AST node (or NULL)
    Leave the token pointer at the next unconsumed token

Where Should Consumption Happen?

Let me show you with a concrete example. Let's parse: cat file.txt > output
c

// This function needs to:
// - recognize redirections and words
// - consume each token as it processes them
// - build a t_command structure
// - return a node containing that command

t_ast_node *parse_simple_cmd(t_token **tokens, size_t *pos)
{
    t_command *cmd;
    t_list *redirs = NULL;
    t_list *args = NULL;
    
    // Loop while we see redirections or words
    while (tokens[*pos]->type != TOKEN_EOF &&
           tokens[*pos]->type != TOKEN_PIPE &&
           tokens[*pos]->type != TOKEN_AND_IF &&
           tokens[*pos]->type != TOKEN_OR_IF &&
           tokens[*pos]->type != TOKEN_R_PAREN)
    {
        if (is_redirection(tokens[*pos]))
        {
            // CONSUME the redirection token here
            add_redir(&redirs, tokens, pos);  // this will advance *pos
        }
        else if (tokens[*pos]->type == TOKEN_WORD)
        {
            // CONSUME the word token here
            add_argument(&args, tokens[*pos]->value);
            (*pos)++;  // advance position
        }
        else
            break;
    }
    
    // Now create the command structure
    cmd = make_command(args, redirs);
    
    // Create and return the node
    return make_astnode(AST_SIMPLE_CMD, cmd);
}

Key Insight: Separation of Concerns

    Parsing functions (parse_simple_cmd, parse_pipeline, etc.) handle:
        Token consumption ((*pos)++)
        Grammar rules (what can follow what)
        Building the tree structure
    Helper functions (make_astnode, make_command, add_redir) handle:
        Memory allocation
        Data structure creation
        No token consumption (except add_redir might consume the file name)

Let's Design add_redir Together

Here's how I'd structure it:
c

// This function consumes a redirection operator and its filename
// Returns true on success, false on error
bool add_redir(t_list **redir_list, t_token **tokens, size_t *pos)
{
    t_redir *redir;
    
    // Current token must be a redirection operator
    if (!is_redirection(tokens[*pos]))
        return false;
    
    redir = malloc(sizeof(t_redir));
    if (!redir)
        return false;
    
    // Determine redirection type
    if (tokens[*pos]->type == TOKEN_REDIR_IN)
        redir->type = REDIR_IN;
    else if (tokens[*pos]->type == TOKEN_REDIR_OUT)
        redir->type = REDIR_OUT;
    else if (tokens[*pos]->type == TOKEN_APPEND)
        redir->type = APPEND;
    // ... handle heredoc separately
    
    redir->fd = tokens[*pos]->fd;  // might be -1 for default
    (*pos)++;  // CONSUME the redirection operator
    
    // Next token MUST be a filename (or delimiter for heredoc)
    if (tokens[*pos]->type != TOKEN_WORD)
    {
        free(redir);
        return false;  // syntax error!
    }
    
    redir->file = ft_strdup(tokens[*pos]->value);
    (*pos)++;  // CONSUME the filename
    
    // Add to list
    ft_lstadd_back(redir_list, ft_lstnew(redir));
    return true;
}

Question for You: Heredoc

Notice I said "handle heredoc separately". Why?

Think about this: When you see << EOF, what should happen?

    Should you read the here-document content during parsing?
    Or should you just note that there's a heredoc and handle it during execution?

The typical approach is to create a temporary file during parsing, but that's complex. What's your instinct?
Your make_astnode Function

This should be simple - just allocate and initialize:
c

t_ast_node *make_astnode(t_node_type type, void *data)
{
    t_ast_node *node;
    
    node = malloc(sizeof(t_ast_node));
    if (!node)
        return NULL;
    
    node->type = type;
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    
    return node;
}

This function does NOT consume tokens. It just creates nodes.
Next Steps for You

    Implement add_redir as I've outlined above
    Complete parse_simple_cmd to collect arguments and redirections
    Test with simple cases like:
        cat file.txt
        cat < input.txt
        cat > output.txt
        cat < input.txt > output.txt

Once you have simple commands working, we'll tackle pipes and logical operators.

Question: Looking at your current code, you have add_redir(redirs) with only one argument. What information does add_redir need to do its job? Think about what you need to pass to it.

Show me your implementation of either add_redir or parse_simple_cmd and we'll refine it together!


