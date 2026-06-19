#include <stdio.h>
#include <stdlib.h>

typedef struct tree_node 
{
	char				data;					// data
	struct tree_node*	first_child;			// 첫번째 자식
	struct tree_node*	next_sibling;			// 첫번째 자식의 형제 node
} tree_node;

tree_node*	create_node(char data)
{
	tree_node* node = (tree_node*)malloc(sizeof(tree_node));
	if (node == NULL)
	{
		printf("memory allocation failed\n");
		exit(1);
	}

	node -> data = data;
	node -> first_child = NULL;
	node -> next_sibling = NULL;

	return node;
}

void add_child(tree_node* parent, tree_node* child)
{
	if (parent == NULL || child == NULL) return ;

	if (parent -> first_child == NULL) 
	{
		parent -> first_child = child;
		return ;
	}

	tree_node* current_child = parent -> first_child;
	while (current_child -> next_sibling != NULL) current_child = current_child -> next_sibling;

	current_child -> next_sibling = child;
}

void print_tree(tree_node* now, int depth)
{
	if (now == NULL) return ;

	for (int i = 0; i < depth; i++) printf("  ");
	
	printf("%c\n", now -> data);

	print_tree(now -> first_child, depth + 1);
	print_tree(now -> next_sibling, depth);
}

void free_tree(tree_node* node) 
{
	if (node == NULL) return ;

	free_tree(node -> first_child);
	free_tree(node -> next_sibling);

	free(node);
}


int main(void)
{
	tree_node* a = create_node('a');
	tree_node* b = create_node('b');
	tree_node* c = create_node('c');
	tree_node* d = create_node('d');
	tree_node* e = create_node('e');
	tree_node* f = create_node('f');

	add_child(a, b);
	add_child(a, c);

	add_child(b, d);
	add_child(b, e);

	add_child(c, f);

	print_tree(a, 0);

	free_tree(a);

	return 0;
}