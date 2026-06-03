#include <readline/readline.h>
#include <readline/history.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 3

char	**ft_split(char const *s, char c);

int main()
{
	char *line = NULL;

	while (1)
	{
		line = readline("$ ");
		if (line == NULL || strlen(line) == 0)
		{
			free(line);
			break;
		}
		add_history(line);

		char **strs;
		strs = ft_split(line, ' ');

		int i = -1;
		while (strs[++i])
			printf("%s\n", strs[i]);

		free(line);
	}
	printf("exit\n");
	return 0;
}

static void	free_all(char **arr, int words)
{
	int	i;

	i = 0;
	while (i < words)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static int	count_words(char const *str, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] == c)
			i++;
		if (str[i])
			count++;
		while (str[i] && str[i] != c)
			i++;
	}
	return (count);
}

static char	*get_next_word(char const *str, char c, int *index)
{
	char	*word;
	int		len;
	int		i;

	len = 0;
	while (str[*index + len] && str[*index + len] != c)
		len++;
	word = (char *)malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = str[*index + i];
		i++;
	}
	word[i] = '\0';
	*index += len;
	return (word);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;
	int		i;
	int		j;

	if (!s)
		return (NULL);
	arr = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!arr)
		return (NULL);
	i = 0;
	j = 0;
	while (i < count_words(s, c))
	{
		while (s[j] == c)
			j++;
		arr[i] = get_next_word(s, c, &j);
		if (!arr[i])
		{
			free_all(arr, i);
			return (NULL);
		}
		i++;
	}
	arr[i] = NULL;
	return (arr);
}
