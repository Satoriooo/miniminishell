#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// トークンの種類
typedef enum {
	TK_RESERVED,	// 記号
	TK_NUM,			// 整数トークン
	TK_EOF,			// 入力の終わりを表すトークン
} TokenKind;

typedef struct Token Token;

// トークン型
struct Token {
	TokenKind kind;	// トークンの型
	Token *next;	// 次の入力トークン
	int val;		// kindがTK_NUMの場合、その数値
	char *str;		// トークン文字列
};

// ==========================================
// ★ 解析の状態（Parser）を管理する構造体
// ==========================================
typedef struct {
	Token *token; // 構造体の中に、現在着目しているトークンを持つ
} Parser;

// エラーを報告するための関数
void error(char *fmt, ...) {
	va_list ap;
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	fprintf(stderr, "\n");
	exit(1);
}

// 引数はすべて「Parserのポインタ（p）」に統一		
bool consume(Parser *p, char op)
{
	// p->token で現在のトークンにアクセスできる
	if (p->token->kind != TK_RESERVED || p->token->str[0] != op)
		return false;
	
	// 次のトークンに進める処理も直感的
	p->token = p->token->next;
	return true;
}

void expect(Parser *p, char op)
{
	if (p->token->kind != TK_RESERVED || p->token->str[0] != op)
		error("It's not '%c'. \n", op);
	p->token = p->token->next;
}

int expect_number(Parser *p)
{
	if (p->token->kind != TK_NUM)
		error("It's not int.\n");
	int val = p->token->val;
	p->token = p->token->next;
	return val;
}

bool at_eof(Parser *p)
{
	return p->token->kind == TK_EOF;
}

Token *new_token(TokenKind kind, Token *cur, char *str)
{
	Token *tok = calloc(1, sizeof(Token));
	tok->kind = kind;
	tok->str = str;
	cur->next = tok;
	return tok;
}

Token *tokenize(char *p)
{
	Token head;
	head.next = NULL;
	Token *cur = &head;

	while(*p)
	{
		if (isspace(*p))
		{
			p++;
			continue;
		}

		if (*p == '+' || *p == '-')
		{
			cur = new_token(TK_RESERVED, cur, p++);
			continue;
		}

		if (isdigit(*p))
		{
			cur = new_token(TK_NUM, cur, p);
			cur->val = strtol(p, &p, 10);
			continue;
		}

		error("Can't takenize.\n");
	}

	new_token(TK_EOF, cur, p);
	return head.next;
}

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		error("The number of arguments are incorrect.\n");
		return 1;
	}

	// 1. まずは通常通りトークナイズ
	Token *head = tokenize(argv[1]);

	// 2. Parser構造体の変数を作って、トークンをセットする
	Parser parser;
	parser.token = head;

	// 各関数には、この parser のアドレス（&parser）を渡す
	printf("First value:	%d\n", expect_number(&parser));

	while(!at_eof(&parser))
	{
		if (consume(&parser, '+'))
		{
			printf("add value:	%d\n", expect_number(&parser));
			continue;
		}

		expect(&parser, '-');
		printf("subst value:	%d\n", expect_number(&parser));
	}

	printf("Calculate ...\n");
	return 0;
}