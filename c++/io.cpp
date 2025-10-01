#include "io.h"

int readArray(std::ifstream &ifs, Array *arr)
{
    std::string a;
    while(ifs >> a)
    {
        arr->add(a);
    }
    return 0;
}

void writeArray(std::ofstream &ofs, Array *arr)
{
    ofs << arr->print();
}

int readForwardList(std::ifstream &ifs, ForwardList *fl)
{
    std::string a;
    ForwardListNode *tail;
    while(ifs >> a)
    {
        if(fl->head == nullptr)
        {
            fl->addHead(a);
            tail = fl->head;
        }
        else
        {
            tail->next = new ForwardListNode(a);
            tail = tail->next;
        }
    }
    return 0;
}

void writeForwardList(std::ofstream &ofs, ForwardList *fl)
{
    ofs << fl->printFromHead();
}

int readList(std::ifstream &ifs, List *l)
{
    std::string a;
    while(ifs >> a)
    {
        l->addTail(a);
    }
    return 0;
}

void writeList(std::ofstream &ofs, List *l)
{
    ofs << l->printFromHead();
}

int readStack(std::ifstream &ifs, Stack *s)
{
    std::string a;
    while(ifs >> a)
    {
        s->push(a);
    }
    return 0;
}

void writeStackRec(std::ofstream &ofs, StackNode *sn)
{
    if(sn == nullptr)
        return;
    writeStackRec(ofs, sn->prev);
    ofs << sn->key << " ";
}

void writeStack(std::ofstream &ofs, Stack *s)
{
    writeStackRec(ofs, s->top);
}

int readQueue(std::ifstream &ifs, Queue *q)
{
    std::string a;
    while(ifs >> a)
    {
        q->push(a);
    }
    return 0;
}

void writeQueue(std::ofstream &ofs, Queue *q)
{
    ofs << q->print();
}

int readTreeNode(std::ifstream &ifs, TreeNode *&node, TreeNode *nil)
{
    std::string a;
    if(ifs >> a)
    {
        int colorIndex = a.size()-1;
        std::string keystr(a.begin(), a.end() - 1);
        if(!(a == "00" || ((a[colorIndex] == 'R' || a[colorIndex] == 'B') && isNumber(keystr))))
        {
            return 2;//not node
        }
        if(a == "00")
        {
            node = nil;
        }
        else
        {
            node = new TreeNode(std::stoi(keystr), nil);
            if(a[colorIndex] == 'R')
                node->color = red;
            else
                node->color = black;
        }
    }
    else
    {
        return 1;//nothing
    }
    return 0;
}

int readTree(std::ifstream &ifs, Tree *t)
{
    std::string a;
    TreeNode *node;
    std::queue<TreeNode*> q;
    switch(readTreeNode(ifs, node, t->nil))
    {
        case 0:
            t->root = node;
            q.push(node);
            break;
        case 1:
            return 0;
        case 2:
            return 1;
    }
    while(!q.empty())
    {
        node = q.front();
        q.pop();
        if(node != t->nil)
        {
            TreeNode *l;
            TreeNode *r;
            if(readTreeNode(ifs, l, t->nil) || readTreeNode(ifs, r, t->nil))
            {
                return 1;
            }
            node->right = r;
            node->left = l;
            if(l != t->nil)
            {
                l->parent = node;
                q.push(l);
            }
            if(r != t->nil)
            {
                r->parent = node;
                q.push(r);
            }
        }
    }
    
    return 0;
}

void writeTree(std::ofstream &ofs, Tree *t)
{
    if(t->root == t->nil)
    {
        ofs << "";
        return;
    }
    
    std::queue<TreeNode*> q;
    q.push(t->root);
    while (!q.empty())
    {
        TreeNode* node = q.front();
        q.pop();
        if(node != t->nil)
        {
            ofs << node->key;
            if(node->color == black)
                ofs << "B";
            else
                ofs << "R";
            ofs << " ";
            q.push(node->left);
            q.push(node->right);
        }
        else
        {
            ofs << "00 ";
        }
    }
}

bool isNumber(std::string s)
{
    if(!(s[0] == '-' || (s[0] >= '0' && s[0] <= '9')))
        return false;

    for(int i = 1; i < s.size(); i++)
    {
        if(s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}