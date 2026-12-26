#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

Node* createNode(char data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* buildTree(char s[]) {
    Node *root;
    Node *queue[100];
    int front = 0, rear = 0, i = 0;

    if (s[0] == '#' || s[0] == '\0')
        return NULL;

    root = createNode(s[i++]);
    queue[rear++] = root;

    while (front < rear && s[i] != '\0') {
        Node *temp = queue[front++];

        if (s[i] != '#') {
            temp->left = createNode(s[i]);
            queue[rear++] = temp->left;
        }
        i++;

        if (s[i] == '\0')
            break;

        if (s[i] != '#') {
            temp->right = createNode(s[i]);
            queue[rear++] = temp->right;
        }
        i++;
    }

    return root;
}

void preorder(Node *root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

void postorder(Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}

void iterativeInorder(Node *root) {
    Node *stack[100];
    int top = -1;
    Node *current = root;

    while (current != NULL || top != -1) {
        while (current != NULL) {
            stack[++top] = current;
            current = current->left;
        }

        current = stack[top--];
        printf("%c ", current->data);
        current = current->right;
    }
}

void levelOrder(Node *root) {
    if (root == NULL)
        return;

    Node *queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        Node *temp = queue[front++];

        printf("%c ", temp->data);

        if (temp->left != NULL)
            queue[rear++] = temp->left;

        if (temp->right != NULL)
            queue[rear++] = temp->right;
    }
}

int countNodes(Node *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

int countLeaves(Node *root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left)
         + countLeaves(root->right);
}

int countDegree2(Node *root) {
    if (root == NULL)
        return 0;

    int count = (root->left != NULL &&
                 root->right != NULL) ? 1 : 0;

    return count + countDegree2(root->left)
                 + countDegree2(root->right);
}

int height(Node *root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + (leftHeight > rightHeight ?
                leftHeight : rightHeight);
}

int isFull(Node *root) {
    if (root == NULL)
        return 1;

    if (root->left == NULL && root->right == NULL)
        return 1;

    if (root->left != NULL && root->right != NULL)
        return isFull(root->left) && isFull(root->right);

    return 0;
}

int main() {
    char s[100];

    printf("Enter level-order tree (# for NULL): ");
    scanf("%99s", s);

    Node *root = buildTree(s);

    printf("\nRecursive Preorder: ");
    preorder(root);

    printf("\nRecursive Inorder: ");
    inorder(root);

    printf("\nRecursive Postorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    levelOrder(root);

    int n = countNodes(root);
    int leaves = countLeaves(root);
    int degree2 = countDegree2(root);
    int h = height(root);

    printf("\n\nTotal Nodes: %d", n);
    printf("\nLeaf Nodes: %d", leaves);
    printf("\nDegree 2 Nodes: %d", degree2);
    printf("\nHeight: %d", h);

    printf("\nCheck n0 = n2 + 1: ");

    if (n == 0)
        printf("N/A (Empty Tree)");
    else if (leaves == degree2 + 1)
        printf("Verified");
    else
        printf("Not Verified");

    long long maximum = 0;

    if (h < 63)
        maximum = (1LL << h) - 1;

    printf("\nMaximum Nodes for Height %d: %lld",
           h, maximum);

    printf("\nIs Full Binary Tree: %s",
           isFull(root) ? "Yes" : "No");

    return 0;
}

