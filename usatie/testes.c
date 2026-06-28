#include <stdio.h>
#include <stdlib.h>

char	**ft_split(char const *s, char c)


int main()
{
	extern char **environ;
	char 		*str;
	char		*list;

	int i = -1;

	str = getenv("PATH");
	list = ft_spli
	//while (list[++i])
		printf("%s\n", list);
}

#include <stdlib.h>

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