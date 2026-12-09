#include <iostream>
#include <fstream>
using namespace std;

struct Folder
{
    string name;
    Folder *left, *right;
};

Folder* createFolder(string name)
{
    Folder *temp = new Folder;
    temp->name = name;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

void preorder(Folder *root)
{
    if(root != NULL)
    {
        cout << root->name << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Folder *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        cout << root->name << " ";
        inorder(root->right);
    }
}

void postorder(Folder *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->name << " ";
    }
}

struct File
{
    int id;
    string name;
    File *left, *right;
};

File* insertFile(File *root, int id, string name)
{
    if(root == NULL)
    {
        File *temp = new File;
        temp->id = id;
        temp->name = name;
        temp->left = NULL;
        temp->right = NULL;
        return temp;
    }

    if(id < root->id)
        root->left = insertFile(root->left, id, name);
    else if(id > root->id)
        root->right = insertFile(root->right, id, name);

    return root;
}

void searchFile(File *root, int id)
{
    if(root == NULL)
    {
        cout << "File not found\n";
        return;
    }

    if(root->id == id)
        cout << "File found: " << root->name << endl;
    else if(id < root->id)
        searchFile(root->left, id);
    else
        searchFile(root->right, id);
}

int heap[50], n = 0;

void insertTask(int priority)
{
    n++;
    int i = n;

    while(i > 1 && priority > heap[i/2])
    {
        heap[i] = heap[i/2];
        i = i/2;
    }

    heap[i] = priority;
}

void displayHeap()
{
    for(int i = 1; i <= n; i++)
        cout << heap[i] << " ";
}

int main()
{
    try
    {
        Folder *root = createFolder("Main");
        root->left = createFolder("Documents");
        root->right = createFolder("Pictures");
        root->left->left = createFolder("College");
        root->left->right = createFolder("Personal");

        cout << "Preorder: ";
        preorder(root);

        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        File *files = NULL;

        files = insertFile(files, 20, "Notes");
        files = insertFile(files, 10, "Assignment");
        files = insertFile(files, 30, "Project");

        cout << "\n\nSearching file ID 10:\n";
        searchFile(files, 10);

        ofstream fout("files.txt");
        fout << "20 Notes\n";
        fout << "10 Assignment\n";
        fout << "30 Project\n";
        fout.close();

        cout << "\nFile records saved successfully.\n";

        insertTask(40);
        insertTask(80);
        insertTask(60);
        insertTask(90);

        cout << "\nPriority tasks: ";
        displayHeap();
    }
    catch(...)
    {
        cout << "An error occurred.";
    }

    return 0;
}
