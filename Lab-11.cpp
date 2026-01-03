#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* Left  ;        // points  to the Left  t child box
    Node* Right;            // points to the Right child box
    int height;                // to track a record of the height of tree
}
;
//  the Function to create a new node
Node* createnode(int value) {
    Node* n = new Node();
    n->data = value;
    n->Left   = NULL;
    n->Right = NULL;
    n->height = 1;
    return n;
}
;

int height(Node* n)                   // a helping funtion for accessing the height of the node
{
    if (n == NULL) {


        return 0;
    }
    return n->height;

}

int Balancefactor(Node* n) {
    if (n == NULL) {
        return 0;
    }
    return height(n->Left  ) - height(n->Right);

}

// function for Right rotation LL in AVL
Node* Right(Node* a) {

    Node* b = a->Left;
    Node* c = b->Right;

    // for rotation
    b->Right = a;
    a->Left = c;

    // update height 

    a->height = max(height(a->Left), height(a->Right)) + 1;
    b->height = max(height(b->Left), height(b->Right)) + 1;

    return b;

}

// function for Left   rotation RR in AVL
Node* Left(Node* b) {

    Node* a = b->Right;
    Node* c = a->Left;

    // for rotation
    a->Left = b;
    b->Right = c;

    // update height 
    b->height = max(height(b->Left), height(b->Right)) + 1;
    a->height = max(height(a->Left), height(a->Right)) + 1;


    return a;

}

// maxx function for tracking the height of tree 
int max(int a, int b) {

    if (a > b) {
        return a;
    }
    else return b;
}
// Function for  inserting a number into the tree
Node* insert(Node* parent, int value)
{
    if (parent == NULL) {
        return
            createnode(value);
    }
    if (value < parent->data) {
        parent->Left   = insert(parent->Left  , value);
    }

    else if (value > parent->data) {
        parent->Right = insert(parent->Right, value);
    }
    else return parent;
    // 2. Update height
    parent->height = 1 + max(height(parent->Left  ),
        height(parent->Right));

    // 3. obtain the balance factor
    int balance = Balancefactor(parent);

    // 4. Applying rotations

    // LL 
    if (balance > 1 && value < parent->Left  ->data)
        return Right(parent);


    // RR case 
    if (balance <-1 && value > parent->Right->data)
        return Left(parent);

    // LR case 
    if (balance > 1 && value > parent->Left  ->data) {
        parent->Left   = Left  (parent->Left  );
        return Right(parent);
    }

    // Rl case 
    if (balance < -1 && value < parent->Right->data)
    {
        parent->Right = Right(parent->Right);
        return Left  (parent);
    }

    return parent;





}




// function for inorder printing 
void inorder(Node* parent) {
    if (parent == NULL)return;
    inorder(parent->Left  );
    cout << parent->data << " ";
    inorder(parent->Right);
}

// function for preorder printing 
void preorder(Node* parent) {
    if (parent == NULL)return;
    ;
    cout << parent->data << " ";
    preorder(parent->Left  );
    preorder(parent->Right);
}

// function for postorder printing 
void postorder(Node* parent) {
    if (parent == NULL)return;
    ;

    postorder(parent->Left  );
    postorder(parent->Right);
    cout << parent->data << " ";
}

int main() {

    Node* parent = NULL;
    int choice, value;
    cout << "\n1 Insert\n2 Inorder\n3 Preorder\n4 Postorder\n5 Exit\n";


    while (true) {
        cin >> choice;
        switch (choice) {

        case 1:
            cout << "Enter value: ";
            cin >> value;
            parent = insert(parent, value);
            break;

        case 2:
            cout << "In order: ";
            inorder(parent);
            cout << endl;
            break;

        case 3:
            cout << "preorder: ";
            preorder(parent);
            cout << endl;
            break;

        case 4:
            cout << "postorder: ";

            postorder(parent);
            cout << endl;
            break;
        case 5:
            cout << "Exiting program\n";
            return 0;
            break;

        default:
            cout << "Invalid choice\n";
        }
    }
}