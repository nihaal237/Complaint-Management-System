#include <iostream>
using namespace std;

//Contains All The User Data

class User
{
    friend std::ostream& operator<<(ostream&, const User&);

private:
    int UserID;
    string UserName;
    string Email;
    string Country;
    string Type;

public:
    User(int _UserID = 0, string _UserName = "", string _Email = "", string _Country = "", string _Type = "") //constructor using member initializer list
        : UserID(_UserID), UserName(_UserName), Email(_Email), Country(_Country), Type(_Type) {}


    User& operator*() { //deference operator for cout
        return *this;
    }

    int GetUserID() {
        return UserID;
    }

    string GetUserName() {
        return UserName;
    }

    string GetEmail() {
        return Email;
    }

    string GetCountry() {
        return Country;
    }

    string GetType() {
        return Type;
    }

    ~User() {
        //does nothing 
    }
};

ostream& operator<<(ostream& out, const User& obj)  //cout operator for printing user data
{
    out << "User ID: " << obj.UserID << endl;
    out << "User Name: " << obj.UserName << endl;
    out << "Email: " << obj.Email << endl;
    out << "Country: " << obj.Country << endl;
    out << "Type of User: " << obj.Type << endl;

    return out;
}

template<class I>
class SLL
{
private:
    class SLLNode //each node contains an iterator pointing to the dll node
    {
    public:
        I PointerToNode; //iterator pointing to the dll node
        SLLNode* next;

        SLLNode() { //default constructor
            next = 0;
        }

        SLLNode(I data, SLLNode* _next = 0) { //parametrized constructor
            PointerToNode = data;
            next = _next;
        }

        ~SLLNode() {
            next = 0;
        }
    };

    SLLNode* head;
    SLLNode* tail;

public:

    SLL() { //empty contructor
        head = new SLLNode(0, nullptr); //dummy nodes
        tail = new SLLNode(0, nullptr);
        head->next = tail;
    }

    SLL(const SLL& other) { //copy constructor

        head = new SLLNode(0, nullptr);  // Dummy head node
        tail = new SLLNode(0, nullptr);  // Dummy tail node
        head->next = tail;

        SLLNode* current = other.head->next;
        SLLNode* last = head;

        while (current != nullptr && current != other.tail)
        {
            SLLNode* newNode = new SLLNode(current->PointerToNode);
            last->next = newNode;
            last = newNode;
            current = current->next;
        }

        last->next = tail;
    }

    void InsertAtStart(I PointerToNodeToInsert) { //I would be my iterator pointing to the dll node
        SLLNode* temp = head->next;
        head->next = new SLLNode(PointerToNodeToInsert, temp);
    }

    SLLNode* SearchNode(int UserID) { //Search Node in Sll
        for (SLLNode* temp = head->next;temp != tail;temp = temp->next)
        {
            if ((*(temp->PointerToNode))->GetUserID() == UserID)
            {
                return temp;
            }
        }
        return 0; //if not found return null
    }

    void RemoveNodeFromSLL(int UserID) { //Remove Node from SLL after deletion of user

        SLLNode* ToRemoveNode = SearchNode(UserID); //find node

        if (head->next->next == tail) //in case of one node in sll
        {
            head->next = tail;
            delete ToRemoveNode;
        }
        else
        {
            SLLNode* Previous = head;
            for (SLLNode* temp = head;temp->next != ToRemoveNode;temp = temp->next)  //find for previous
            {
                Previous = Previous->next;
            }
            Previous->next = ToRemoveNode->next;
            delete ToRemoveNode;
        }
    }

    bool PrintSLL() { //Print all users data in the sll
        bool Found = false;
        for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
        {
            Found = true;
            cout << *(*(temp->PointerToNode)); //prints user data
            cout << endl;
            cout << "-------------------------------" << endl;
        }
        return Found;
    }

    ~SLL() {

        SLLNode* temp = 0;
        while (head != 0)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

template<class T, class I>
class AVLTreeGroupIndexonUsers //avl tree for country and type
{
private:
    class AVLNode
    {
    public:
        T data; //country or type
        SLL<I>* ListUsers; //Single Linked List of Iterators pointing to dll nodes
        int height;
        AVLNode* left;
        AVLNode* right;

        AVLNode() { //default constructor
            left = 0;
            right = 0;
        }

        AVLNode(T _data, I NodeToInsert, AVLNode* _left = 0, AVLNode* _right = 0) //parametrized constructor
            : data(_data), left(_left), right(_right), height(0)
        {
            ListUsers = new SLL<I>();
            ListUsers->InsertAtStart(NodeToInsert);
        }
        ~AVLNode() {
            delete ListUsers;
            ListUsers = 0;
            left = 0;
            right = 0;
        }
    };

    AVLNode* Root;

public:

    AVLTreeGroupIndexonUsers() { //default constructor
        Root = 0;
    }

    int max(int val1, int val2) {
        return (val1 > val2) ? val1 : val2;
    }

    int height(AVLNode* nodeptr) { //find height of an avl node
        if (nodeptr == nullptr)
        {
            return -1;
        }

        int left = -1, right = -1;
        if (nodeptr->left)
            left = nodeptr->left->height;
        if (nodeptr->right)
            right = nodeptr->right->height;

        return max(left, right) + 1;
    }

    T DisplayIndex(T data) { //display the index on the avl tree 
        if (RecursiveSearch(Root, data))
        {
            return RecursiveSearch(Root, data)->data; //returns the index which would be country or type
        }
    }

    void rightRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->left->right;

        AVLNode* y = x->left;

        y->right = x;

        x->left = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void leftRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->right->left;

        AVLNode* y = x->right;

        y->left = x;

        x->right = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void doubleLeftRightRotation(AVLNode*& X)
    {
        leftRotate(X->left);
        rightRotate(X);
    }

    void doubleRightLeftRotation(AVLNode*& X)
    {
        rightRotate(X->right);
        leftRotate(X);
    }

    void balance(AVLNode*& x) //mantain the avl structure
    {
        if (x == nullptr)
            return;

        if (height(x->right) - height(x->left) < -1)
            if (height(x->left->left) >= height(x->left->right))
                rightRotate(x);
            else
                doubleLeftRightRotation(x);
        else if (height(x->right) - height(x->left) > 1)
            if (height(x->right->right) >= height(x->right->left))
                leftRotate(x);
            else
                doubleRightLeftRotation(x);
        x->height = max(height(x->left), height(x->right)) + 1;
    }


    void RecursiveInsert(AVLNode*& nodeptr, T _data, I _PointerToNode) //Recursive Insertion in AVL
    {
        if (nodeptr == nullptr) {
            nodeptr = new AVLNode(_data, _PointerToNode); //if index doesnt already exist make new index and point pointer in avl node to dll node
        }
        else if (_data == nodeptr->data) {
            nodeptr->ListUsers->InsertAtStart(_PointerToNode);  //if index already exits then just add pointer to that dll node in avl node
        }
        else if (_data < nodeptr->data) {
            RecursiveInsert(nodeptr->left, _data, _PointerToNode);
        }
        else
        {
            RecursiveInsert(nodeptr->right, _data, _PointerToNode);
        }

        balance(nodeptr);  // Balance the tree after insert
    }

    void Insert(T _data, I _PointerToNode) { //wrapper function
        RecursiveInsert(Root, _data, _PointerToNode);
    }

    AVLNode* RecursiveSearch(AVLNode* ptr, T val) //Recursive Searching in AVL
    {
        if (ptr == 0)
            return 0;
        else if (ptr->data == val)
            return ptr;
        else if (ptr->data < val)
            return RecursiveSearch(ptr->right, val);
        else if (ptr->data > val)
            return RecursiveSearch(ptr->left, val);
    }


    SLL<I>* SearchUsersinAVL(T datatosearch) { ////wrapper function
        if (RecursiveSearch(Root, datatosearch))
        {
            return RecursiveSearch(Root, datatosearch)->ListUsers; //returns the single linked list of pointer to dll nodes i.e users
        }
        else
            return 0;
    }

    AVLNode* findMin(AVLNode* t) { //find successor

        if (t == 0) {
            return 0;
        }

        if (t->left == 0)
            return t;

        findMin(t->left);
    }

    void RecursiveRemove(const T& x, AVLNode*& t)
    {
        if (t == nullptr)

            return; // Item not found; do nothing

        if (x < t->data)

            RecursiveRemove(x, t->left);

        else if (t->data < x)

            RecursiveRemove(x, t->right);

        else if (t->left != nullptr && t->right != nullptr) //Two children
        {
            AVLNode* Successor = findMin(t->right);
            t->data = Successor->data;

            if (Successor->ListUsers != nullptr)
            {
                t->ListUsers = new SLL<I>(*Successor->ListUsers); //envoke copy constuctor for deep copying the list
            }
            else
            {
                t->ListUsers = nullptr;
            }
        }

        else
        {
            AVLNode* oldNode = t;

            if (t->left != nullptr)
                t = t->left;
            else
                t = t->right;

            delete oldNode;

        }

        balance(t); // same as insertion
    }

    SLL<I>* DeleteusersInAVL(const T& x) { //wrapper function
        SLL<I>* List = SearchUsersinAVL(x);
        RecursiveRemove(x, Root); //delete the avl node i.e the index only
        return List; //return the pointer to the list of iterators pointing to dll nodes
    }

    void RemoveNodeFromSLL(T category, int UserIDtoRemove)
    {
        //look for the category first 
        if (RecursiveSearch(Root, category))
        {
            SLL<I>* List = RecursiveSearch(Root, category)->ListUsers; //would be returning pointer to the sll
            List->RemoveNodeFromSLL(UserIDtoRemove); //would remove the pointer pointing to the UserID to remove
        }
    }

    void AVLDeletion(AVLNode*& t) //deletion through post order traversal
    {
        if (t)
        {
            AVLDeletion(t->left);
            AVLDeletion(t->right);
            delete t;
        }

    }

    ~AVLTreeGroupIndexonUsers()
    {
        AVLDeletion(Root);
        Root = 0;

    }

};

template<class T, class I>
class AVLTreeSingleIndex //Avl tree for email and username and user id
{
private:
    class AVLNode
    {
    public:
        T data; //can be username,user id or email
        I PointerToUser; //an iterator pointing to the user 
        int height;
        AVLNode* left;
        AVLNode* right;

        AVLNode(T _data, I _PointerToUser, AVLNode* _left = 0, AVLNode* _right = 0) //parametrized constructor
        {
            height = 0;
            data = _data;
            PointerToUser = _PointerToUser;
            left = _left;
            right = _right;
        }

        ~AVLNode()
        {
            left = 0;
            right = 0;
        }
    };

    AVLNode* Root;

public:
    AVLTreeSingleIndex() { //default constructor
        Root = 0;
    }

    int max(int val1, int val2) {
        return (val1 > val2) ? val1 : val2;
    }

    int height(AVLNode* nodeptr) { //find height of an avl node
        if (nodeptr == nullptr)
        {
            return -1;
        }

        int left = -1, right = -1;
        if (nodeptr->left)
            left = nodeptr->left->height;
        if (nodeptr->right)
            right = nodeptr->right->height;

        return max(left, right) + 1;
    }


    T DisplayIndex(T data) { //display the index on avl tree of a user

        if (RecursiveSearch(Root, data))
        {
            return RecursiveSearch(Root, data)->data; //index
        }

    }

    void rightRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->left->right;

        AVLNode* y = x->left;

        y->right = x;

        x->left = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void leftRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->right->left;

        AVLNode* y = x->right;

        y->left = x;

        x->right = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void doubleLeftRightRotation(AVLNode*& X)
    {
        leftRotate(X->left);
        rightRotate(X);
    }

    void doubleRightLeftRotation(AVLNode*& X)
    {
        rightRotate(X->right);
        leftRotate(X);
    }

    void balance(AVLNode*& x)
    {
        if (x == nullptr)
            return;

        if (height(x->right) - height(x->left) < -1)
            if (height(x->left->left) >= height(x->left->right))
                rightRotate(x);
            else
                doubleLeftRightRotation(x);
        else if (height(x->right) - height(x->left) > 1)
            if (height(x->right->right) >= height(x->right->left))
                leftRotate(x);
            else
                doubleRightLeftRotation(x);
        x->height = max(height(x->left), height(x->right)) + 1;
    }

    AVLNode* returnClosestValueNodeHelper(AVLNode* node, T target)  //Recursive Function
    {
        if (!node)
            return nullptr;

        AVLNode* closestNode = node;
        int closestDiff = abs(target - node->data);  // Initial difference

        while (node)
        {
            int currentDiff = abs(target - node->data);

            // Update closestNode if the current node is closer to the target
            if (currentDiff < closestDiff)
            {
                closestDiff = currentDiff;
                closestNode = node;
            }

            // If target is smaller, go left; if target is greater, go right
            if (target < node->data)
            {
                node = node->left;
            }
            else if (target > node->data)
            {
                node = node->right;
            }
            else
            {
                return node;
            }
        }
        return closestNode;
    }

    I returnClosestValueNode(int target) { //target is the index we want to insert //wrapper function
        return returnClosestValueNodeHelper(Root, target)->PointerToUser; //return the iterator to the node
    }

    void RecursiveInsert(AVLNode*& nodeptr, T _data, I _PointerToNode) //recursive function
    {
        if (nodeptr == nullptr)
        {
            nodeptr = new AVLNode(_data, _PointerToNode);
        }

        else if (_data < nodeptr->data)

            RecursiveInsert(nodeptr->left, _data, _PointerToNode);

        else if (nodeptr->data < _data)

            RecursiveInsert(nodeptr->right, _data, _PointerToNode);

        balance(nodeptr); //balance all nodes from end to root

    }

    void InsertInAVL(T _data, I _PointerToNode) { //wrapper function 

        AVLNode* ToInsert = new AVLNode(_data, _PointerToNode);

        if (Root == 0)
        {
            Root = ToInsert;
        }
        else
        {
            RecursiveInsert(Root, _data, _PointerToNode);
        }

        balance(Root);
    }


    AVLNode* RecursiveSearch(AVLNode* ptr, T val) //recursive function
    {
        if (ptr == 0)
            return 0;
        else if (ptr->data == val)
            return ptr;
        else if (ptr->data < val)
            return RecursiveSearch(ptr->right, val);
        else if (ptr->data > val)
            return RecursiveSearch(ptr->left, val);
    }

    I SearchUserinAVL(T data) { //wrapper function

        if (RecursiveSearch(Root, data))
        {
            return RecursiveSearch(Root, data)->PointerToUser;
        }
        else
            return 0;
    }

    AVLNode* findMin(AVLNode* t) { //find successor
        if (t == 0) {
            return 0;
        }
        if (t->left == 0)
            return t;

        findMin(t->left);
    }

    void RecursiveRemove(const T& x, AVLNode*& t) //recursive function
    {
        if (t == nullptr)

            return; // Item not found; do nothing

        if (x < t->data)

            RecursiveRemove(x, t->left);

        else if (t->data < x)

            RecursiveRemove(x, t->right);

        else if (t->left != nullptr && t->right != nullptr) {//Two children

            t->data = findMin(t->right)->data;
            t->PointerToUser = findMin(t->right)->PointerToUser;

            RecursiveRemove(t->data, t->right);

        }

        else
        {
            AVLNode* oldNode = t;

            if (t->left != nullptr)
                t = t->left;
            else
                t = t->right;

            delete oldNode;

        }

        balance(t); // same as insertion

    }

    I DeleteuserInAVL(const T& x) //this would delete the user from dll
    {
        I Pointer = SearchUserinAVL(x);
        RecursiveRemove(x, Root); //delete the avl node
        return Pointer; //return the pointer to that node in the dll

    }

    void AVLDeletion(AVLNode*& t) //post order traversal
    {
        if (t)
        {
            AVLDeletion(t->left);
            AVLDeletion(t->right);
            delete t;
        }

    }

    ~AVLTreeSingleIndex()
    {
        AVLDeletion(Root);
        Root = 0;
    }

};

class UserList // DLL using dummy nodes for head and tail
{
private:
    class Node
    {
    public:

        User* MyUser;
        Node* next;
        Node* previous;

        Node(User* _MyUser = nullptr, Node* _next = nullptr, Node* _previous = nullptr) //default and parametrized constructor
        {
            MyUser = _MyUser;
            next = _next;
            previous = _previous;
        }

        ~Node()
        {
            delete MyUser;
            next = 0;
            previous = 0;
        }
    };

    class listiterator
    {
    private:
        Node* current;

    public:
        friend class UserList;

        listiterator(Node* ptr = nullptr)
            : current(ptr) {}

        listiterator& operator++() // Pre-increment
        {
            if (current) current = current->next;
            return *this;
        }

        listiterator operator++(int) // Post-increment
        {
            listiterator old = *this;
            ++(*this);
            return old;
        }

        listiterator& operator--() // Pre-decrement
        {
            if (current) current = current->previous;
            return *this;
        }

        listiterator operator--(int) // Post-decrement
        {
            listiterator old = *this;
            --(*this);
            return old;
        }

        User*& operator*() const
        {
            if (current)
                return current->MyUser;
        }

        bool operator==(const listiterator& RHS) const
        {
            return current == RHS.current;
        }

        bool operator!=(const listiterator& RHS) const
        {
            return current != RHS.current;
        }
    };

    AVLTreeSingleIndex<int, listiterator> IndexTreeOnID;
    AVLTreeSingleIndex<string, listiterator> IndexTreeOnUsername;
    AVLTreeSingleIndex<string, listiterator> IndexTreeOnEmail;
    AVLTreeGroupIndexonUsers<string, listiterator> GrpIndexTreeOnCountry;
    AVLTreeGroupIndexonUsers<string, listiterator> GrpIndextreeOnType;

    Node* head;
    Node* tail;

public:
    typedef listiterator Iterator;

    listiterator begin()
    {
        return Iterator(head->next);
    }
    listiterator end()
    {
        return Iterator(tail->previous);
    }

    UserList() { //default constructor
        head = new Node(0, 0, 0);
        tail = new Node(0, 0, 0);
        head->next = tail;
        tail->previous = head;
    }

    string ReturnTypeOfUser(int _ID) {
        Iterator Search = IndexTreeOnID.SearchUserinAVL(_ID);
        return (Search.current->MyUser->GetType());
    }

    string ReturnCountryOfUser(int _ID) {
        Iterator Search = IndexTreeOnID.SearchUserinAVL(_ID);
        return (Search.current->MyUser->GetCountry());
    }


    void InsertAtStart(Node* nodeptr) //insert at start of dll
    {
        Node* newNode = nodeptr;
        head->next->previous = newNode;
        head->next = newNode;
        nodeptr->previous = head;
        nodeptr->next = tail;
    }

    void InsertBefore(Iterator& Insert, Iterator& InsertBefore) //insert before a certain node in dll
    {
        Node* ToInsert = Insert.current;
        Node* InsertBef = InsertBefore.current;

        ToInsert->previous = InsertBef->previous;
        ToInsert->next = InsertBef;

        ToInsert->previous->next = ToInsert;
        ToInsert->next->previous = ToInsert;

    }

    void InsertAfter(Iterator& Insert, Iterator& InsertAfter)  //insert after a certain node in dll
    {
        Node* ToInsert = Insert.current;
        Node* InsertAft = InsertAfter.current;

        ToInsert->previous = InsertAft;
        ToInsert->next = InsertAft->next;

        ToInsert->previous->next = ToInsert;
        ToInsert->next->previous = ToInsert;
    }

    void InsertInList(int UserID, string name, string email, string country, string type)
    {
        User* NewUser = new User(UserID, name, email, country, type); //make new user

        Node* UserinList = new Node(NewUser);//make a DLL node

        Iterator Pointer(UserinList); //make an iterator pointing to that node


        if (head->next == tail)
        {
            IndexTreeOnID.InsertInAVL(UserID, Pointer); //create indexes and insert pointer to dll node in avl node of each tree
            IndexTreeOnUsername.InsertInAVL(name, Pointer);
            IndexTreeOnEmail.InsertInAVL(email, Pointer);
            GrpIndexTreeOnCountry.Insert(country, Pointer);
            GrpIndextreeOnType.Insert(type, Pointer);

            InsertAtStart(UserinList); //insert at start of list in case of empty list
        }
        else
        {
            Iterator ClosestValue = IndexTreeOnID.returnClosestValueNode(UserID); //search for the closest value of our new user index

            Node* ClosestValNode = ClosestValue.current; //point our node to that closest value node

            IndexTreeOnID.InsertInAVL(UserID, Pointer);
            IndexTreeOnUsername.InsertInAVL(name, Pointer);
            IndexTreeOnEmail.InsertInAVL(email, Pointer);
            GrpIndexTreeOnCountry.Insert(country, Pointer);
            GrpIndextreeOnType.Insert(type, Pointer);

            if (UserinList->MyUser->GetUserID() > ClosestValNode->MyUser->GetUserID()) //insert in list accordingly
            {
                InsertAfter(Pointer, ClosestValue);
            }
            else
            {
                InsertBefore(Pointer, ClosestValue);
            }
        }
    }

    Node* SearchAndReturnNodeWithUsername(string name) //search in dll
    {
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetUserName() == name)
                return temp;
        }
        return 0; //not found
    }

    Node* SearchAndReturnNodeWithEmail(string email) //search in dll
    {
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetEmail() == email)
                return temp;
        }
        return 0; //not found
    }

    bool SearchAndPrintAllNodesWithCountry(string country) //worst case
    {
        bool Found = false;
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetCountry() == country)
            {
                Found = true;

            }
        }

        if (Found == true) // if found after traversing dll then no corresponding index exits in avl but it exists in dll
        {
            cout << "Index in AVL: " << -1 << endl;
        }
        else
            return false;

        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetCountry() == country)
            {
                Found = true;
                cout << *(temp->MyUser);
                cout << endl;
                cout << "----------------------" << endl;
            }
        }
        return Found;
    }

    bool SearchAndPrintAllNodesWithType(string type) //worst case
    {
        bool Found = false;


        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetType() == type)
            {
                Found = true;

            }
        }

        if (Found == true) //if found after traversing dll
        {
            cout << "Index in AVL: " << -1 << endl;
        }
        else
            return false;

        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetType() == type)
            {
                Found = true;
                cout << *(temp->MyUser);
                cout << endl;
                cout << "----------------------" << endl;
            }
        }
        return Found;
    }

    bool CheckIfUserExists(int UserID)
    {
        Iterator Search = IndexTreeOnID.SearchUserinAVL(UserID);
        Node* Ptr = Search.current;
        if (Ptr)
            return true;
        else
            return false;
    }

    void SearchUserByID(int UserID) //the avl node will have the user id and in case if it doesnt exist it means user doesnt exist with that id
    {
        Iterator Search = IndexTreeOnID.SearchUserinAVL(UserID);


        Node* Ptr = Search.current;
        if (Ptr)
        {

            cout << "Index in AVL: " << IndexTreeOnID.DisplayIndex(UserID);
            cout << endl;
            cout << *(Ptr->MyUser);
        }
        else
        {
            if (head->next == tail)
            {
                cout << "User List is empty" << endl;
            }
            else
            {
                cout << "User not found" << endl;
            }
        }
    }

    void SearchUserByName(string name)//if the avl index of name doesnt exist it will traverse the dll list in O(n) time
    {
        Iterator Search = IndexTreeOnUsername.SearchUserinAVL(name); //best case time

        Node* Ptr = Search.current;

        if (Ptr)
        {
            cout << "Index in AVL: " << IndexTreeOnUsername.DisplayIndex(name);;
            cout << endl;
            cout << *(Ptr->MyUser);
        }
        else
        {
            if (SearchAndReturnNodeWithUsername(name))
            {
                Node* ptr = SearchAndReturnNodeWithUsername(name); //traverses entire dll in worst case time
                cout << "Index in AVL: " << -1 << endl;
                cout << *(ptr->MyUser);
            }
            else
            {
                if (head->next == tail)
                {
                    cout << "User List is empty" << endl;
                }
                else
                {
                    cout << "User not found" << endl;
                }
            }
        }

    }

    void SearchUserByEmail(string email) // if the avl index of username doesnt exist it will traverse the dll list in O(n) time
    {

        Iterator Search = IndexTreeOnEmail.SearchUserinAVL(email); //best case time

        Node* Ptr = Search.current;
        if (Ptr)
        {
            cout << "Index in AVL: " << IndexTreeOnEmail.DisplayIndex(email);
            cout << endl;
            cout << *(Ptr->MyUser);
        }
        else
        {
            if (SearchAndReturnNodeWithEmail(email)) //search in dll
            {
                Node* ptr = SearchAndReturnNodeWithEmail(email); //traverses entire dll in worst case time
                cout << "Index in AVL " << -1 << endl;
                cout << *(ptr->MyUser);
            }
            else
            {
                if (head->next == tail)
                {
                    cout << "User List is empty" << endl;
                }
                else
                {
                    cout << "User not found" << endl;
                }
            }
        }
    }

    void SearchUsersByCountry(string country)
    {
        SLL<Iterator>* Nodes = GrpIndexTreeOnCountry.SearchUsersinAVL(country); //best case time
        if (Nodes == 0) //if index not found in avl
        {
            if (SearchAndPrintAllNodesWithCountry(country))
            {
                //traverses the entire dll and prints
            }
            else
            {
                cout << "No Users belong to this country" << endl;
            }
        }
        else
        {
            cout << "Index in AVL: " << GrpIndexTreeOnCountry.DisplayIndex(country);
            cout << endl << endl;
            if (!Nodes->PrintSLL())
                cout << "No Users belong to this country" << endl;
        }

    }

    void SearchUsersByType(string type)
    {
        SLL<Iterator>* Nodes = GrpIndextreeOnType.SearchUsersinAVL(type); //best case time
        if (Nodes == 0) //if index not found in avl
        {
            if (SearchAndPrintAllNodesWithType(type))
            {
                //traverses the entire dll and prints
            }
            else
                cout << "No Users have this type" << endl;
        }

        else
        {
            cout << "Index in AVL: " << GrpIndextreeOnType.DisplayIndex(type);
            cout << endl << endl;
            if (!Nodes->PrintSLL())
                cout << "No Users have this type" << endl;
        }
    }

    void DeleteUserByCountry(string country)
    {

        SLL<Iterator>* Nodes = GrpIndexTreeOnCountry.DeleteusersInAVL(country); //only delete the index,not the user
        if (!Nodes)
            cout << "Country not found" << endl;

    }
    void DeleteUserByType(string type)
    {

        SLL<Iterator>* Nodes = GrpIndextreeOnType.DeleteusersInAVL(type); //only delete the index, not the user
        if (!Nodes)
            cout << "Type not found" << endl;

    }

    void RemoveNodefromSLLinCountryIndex(string country, int UserID) //userid of the node we want to remove
    {
        GrpIndexTreeOnCountry.RemoveNodeFromSLL(country, UserID);
    }

    void RemoveNodefromSLLinTypeIndex(string type, int UserID)
    {
        GrpIndextreeOnType.RemoveNodeFromSLL(type, UserID);
    }


    void DeleteUserByID(int UserID) //user will also be deleted in the dll
    {
        Iterator Pointer = IndexTreeOnID.DeleteuserInAVL(UserID);
        Node* Ptr = Pointer.current; //Ptr is the node we want to delete


        if (Ptr)
        {
            User* MyUser = Ptr->MyUser;
            RemoveNodefromSLLinCountryIndex(MyUser->GetCountry(), UserID); //delete pointer to dll node in country index tree
            RemoveNodefromSLLinTypeIndex(MyUser->GetType(), UserID); //delete pointer to dll node in type index tree
            DeleteUserByEmail(MyUser->GetEmail()); //also delete indexes from both trees
            DeleteUserByName(MyUser->GetUserName());

            if (Ptr->next == tail && Ptr->previous == head)
            {
                head->next = tail;
                tail->previous = head;
                delete Ptr;
            }
            else
            {
                Ptr->next->previous = Ptr->previous;
                Ptr->previous->next = Ptr->next;
                delete Ptr;
            }

        }
        else
        {
            if (head->next == tail)
            {
                cout << "User List is Empty" << endl;
            }
            else
            {
                cout << "User not found" << endl;
            }
        }
    }

    bool DeleteUserByName(string name)
    {
        Iterator Pointer = IndexTreeOnUsername.DeleteuserInAVL(name); //just delete the avl node ..do not delete the dll node here
        Node* ptr = Pointer.current;
        if (!ptr)
            return false;
        return true;
    }

    bool DeleteUserByEmail(string email)
    {

        Iterator Pointer = IndexTreeOnEmail.DeleteuserInAVL(email); //just delete the avl node ..do not delete the dll node here
        Node* ptr = Pointer.current;
        if (!ptr)
            return false;
        return true;

    }

    void PrintList() const
    {
        if (head->next == tail)
            cout << "There are no Users in List" << endl;
        else
        {
            int Number = 1;
            for (Node* i = head->next; i != tail; i = i->next)
            {
                cout << Number++ << "." << " ";
                cout << *(i->MyUser);
                cout << "------------------------------------------" << endl;
            }
        }
    }

    ~UserList() {
        Node* temp = nullptr;
        while (head != nullptr)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

//contains all the complaint data
class Complaint
{
    friend ::ostream& operator<<(ostream&, const Complaint&);

private:
    int ComplaintID;
    string complaint;
    int UserID;
    string type;
    string country;
    int priority;

public:

    Complaint() { //default constructor
        ComplaintID = 0;
        UserID = 0;
        complaint = "";
        type = "";
        priority = 0;
        country = "";

    }

    Complaint(int _complaintid, int _UserID, string _complaint, string _type, string _country) { //parametrized constructor
        ComplaintID = _complaintid;
        UserID = _UserID;
        complaint = _complaint;
        type = _type;
        priority = ReturnPriority(_type);
        country = _country;

    }

    void SetPriority(int prio) {
        priority = prio;
    }

    int GetUserID() {
        return UserID;
    }

    string GetUserCountry() {
        return country;
    }

    int GetPriority() {
        return priority;
    }

    int GetComplaintID() {
        return ComplaintID;
    }

    int ReturnPriority(string _type) {
        if (_type == "Platinum")
            return 1;
        if (_type == "Gold")
            return 2;
        if (_type == "Silver")
            return 3;
        if (_type == "New")
            return 4;
        if (_type == "Regular")
            return 5;
    }

    bool operator==(const Complaint& other) const {
        return this->ComplaintID == other.ComplaintID &&
            this->UserID == other.UserID &&
            this->type == other.type &&
            this->complaint == other.complaint;
    }

    ~Complaint()
    {
        //does nothing
    }
};

ostream& operator<<(ostream& out, const Complaint& comp) //prints all the complaint data
{
    cout << "Complaint generated by User ID: " << comp.UserID << endl;
    cout << "Complaint ID: " << comp.ComplaintID << endl;
    cout << "Complaint: " << comp.complaint << endl;
    cout << "User Type: " << comp.type << endl;
    cout << "Country: " << comp.country << endl;
    return out;
}

template<class C>
class SLLforComplaints
{
private:
    class SLLNode
    {
    public:
        C* PointerToComplaint; //pointer pointing to the complaint 
        SLLNode* next;

        SLLNode() {
            PointerToComplaint = nullptr;
            next = 0;
        }

        SLLNode(const C& complaint, SLLNode* _next = 0) {
            PointerToComplaint = new C(complaint); //point to complaint
            next = _next;
        }

        ~SLLNode() {
            next = 0;
            delete PointerToComplaint; //since it contains a new complaint it will not affect the complaint in the priority queue
        }
    };

    SLLNode* head;
    SLLNode* tail;

public:

    SLLforComplaints() { //default constructor
        head = new SLLNode; //dummy nodes
        tail = new SLLNode;
        head->next = tail;
    }

    SLLforComplaints(const SLLforComplaints& other) { //copy constructor

        head = new SLLNode(0, nullptr);  // Dummy head node
        tail = new SLLNode(0, nullptr);  // Dummy tail node
        head->next = tail;

        SLLNode* current = other.head->next;
        SLLNode* last = head;

        while (current != nullptr && current != other.tail)
        {
            SLLNode* newNode = new SLLNode(current->PointerToNode);
            last->next = newNode;
            last = newNode;
            current = current->next;
        }

        last->next = tail;
    }

    void InsertAtStart(C ComplainToInsert) 
    {
        SLLNode* temp = head->next;
        head->next = new SLLNode(ComplainToInsert, temp);
    }

    SLLNode* SearchComplaint(Complaint toremove) { //Search complaint in Sll
        for (SLLNode* temp = head->next;temp != tail;temp = temp->next)
        {
            if ((*(temp->PointerToComplaint)) == toremove)
            {
                return temp;
            }
        }
        return 0;
    }

    void RemoveComplaintsFromSLL(Complaint ToRemove) //Remove complaint from SLL after complaint has been serviced
    {
        SLLNode* ToRemoveNode = SearchComplaint(ToRemove);

        if (head->next->next == tail)
        {
            head->next = tail;
            delete ToRemoveNode;
        }
        else
        {
            SLLNode* Previous = head;
            for (SLLNode* temp = head;temp->next != ToRemoveNode;temp = temp->next)  //search for previous
            {
                Previous = Previous->next;
            }

            Previous->next = ToRemoveNode->next;
            delete ToRemoveNode;
        }

    }

    bool PrintSLL() //Print all complaint data in the sll
    {
        bool Found = false;
        int count = 1;
        for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
        {
            Found = true;
            cout << count++ << ". ";
            cout << (*(temp->PointerToComplaint)); //prints user data
            cout << endl;
            cout << "-------------------------------" << endl;
        }

        return Found;

    }

    ~SLLforComplaints() {
        SLLNode* temp = 0;
        while (head != 0)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

template<class T>//T is my user id or country
class AVLTreeGroupIndexonComplaints
{
private:
    class AVLNode
    {
    public:
        T data; //country or type
        SLLforComplaints<Complaint>* ListComplaints; //Single Linked List of Complaints
        int height;
        AVLNode* left;
        AVLNode* right;

        AVLNode() { //default constructor
            left = 0;
            right = 0;
        }

        AVLNode(T _data, Complaint  ComplaintToInsert, AVLNode* _left = 0, AVLNode* _right = 0)  //parametrized constructor
            : data(_data), left(_left), right(_right), height(0)
        {
            ListComplaints = new SLLforComplaints<Complaint>();
            ListComplaints->InsertAtStart(ComplaintToInsert);
        }
        ~AVLNode() {
            delete ListComplaints;
            left = 0;
            right = 0;
        }
    };

    AVLNode* Root;

public:

    AVLTreeGroupIndexonComplaints() {
        Root = 0;
    }

    int max(int val1, int val2) {
        return (val1 > val2) ? val1 : val2;
    }

    int height(AVLNode* nodeptr) { //find height of an avl node
        if (nodeptr == nullptr)
        {
            return -1;
        }

        int left = -1, right = -1;
        if (nodeptr->left)
            left = nodeptr->left->height;
        if (nodeptr->right)
            right = nodeptr->right->height;

        return max(left, right) + 1;
    }

    void rightRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->left->right;

        AVLNode* y = x->left;

        y->right = x;

        x->left = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void leftRotate(AVLNode*& x)
    {
        AVLNode* orphan = x->right->left;

        AVLNode* y = x->right;

        y->left = x;

        x->right = orphan;

        x->height = height(x);  // update nodes'
        y->height = height(y);  // height values

        x = y;
    }

    void doubleLeftRightRotation(AVLNode*& X)
    {
        leftRotate(X->left);
        rightRotate(X);
    }

    void doubleRightLeftRotation(AVLNode*& X)
    {
        rightRotate(X->right);
        leftRotate(X);
    }

    void balance(AVLNode*& x) { //mantain the avl structure
        if (x == nullptr)
            return;

        if (height(x->right) - height(x->left) < -1)
            if (height(x->left->left) >= height(x->left->right))
                rightRotate(x);
            else
                doubleLeftRightRotation(x);
        else if (height(x->right) - height(x->left) > 1)
            if (height(x->right->right) >= height(x->right->left))
                leftRotate(x);
            else
                doubleRightLeftRotation(x);
        x->height = max(height(x->left), height(x->right)) + 1;
    }


    void RecursiveInsert(AVLNode*& nodeptr, T _data, Complaint _Complaint)
    {
        if (nodeptr == nullptr)
        {
            nodeptr = new AVLNode(_data, _Complaint); //if index doesnt already exist make new index and point pointer in avl node to dll node
        }
        else if (_data == nodeptr->data)
        {
            nodeptr->ListComplaints->InsertAtStart(_Complaint);  //if index already exits then just add pointer to that dll node in avl node
        }
        else if (_data < nodeptr->data) {
            RecursiveInsert(nodeptr->left, _data, _Complaint);
        }
        else
        {
            RecursiveInsert(nodeptr->right, _data, _Complaint);
        }

        balance(nodeptr);  // Balance the tree after insert
    }

    void Insert(T _data, Complaint _complaint) { //wrapper function
        RecursiveInsert(Root, _data, _complaint);
    }

    AVLNode* RecursiveSearch(AVLNode* ptr, T val)
    {
        if (ptr == 0)
            return 0;
        else if (ptr->data == val)
            return ptr;
        else if (ptr->data < val)
            return RecursiveSearch(ptr->right, val);
        else if (ptr->data > val)
            return RecursiveSearch(ptr->left, val);
    }

    SLLforComplaints<Complaint>* SearchComplaintsinAVL(T useridtosearch) { //wrapper function
        if (RecursiveSearch(Root, useridtosearch))
        {
            return RecursiveSearch(Root, useridtosearch)->ListComplaints; //returns the single linked list of pointer to dll nodes i.e users
        }
        else
            return 0;
    }

    AVLNode* findMin(AVLNode* t) { //find successor
        if (t == nullptr) {
            return nullptr; // Tree is empty
        }
        if (t->left == nullptr)
            return t; //min node

        findMin(t->left);
    }

    void RecursiveRemove(const T& x, AVLNode*& t)
    {

        if (t == nullptr)

            return; // Item not found; do nothing

        if (x < t->data)

            RecursiveRemove(x, t->left);

        else if (t->data < x)

            RecursiveRemove(x, t->right);

        else if (t->left != nullptr && t->right != nullptr) //Two children
        {
            AVLNode* Successor = findMin(t->right);
            t->data = Successor->data;

            if (Successor->ListUsers != nullptr)
            {
                t->ListUsers = new SLL<Complaint>(*Successor->ListComplaints); //envoke copy constuctor for deep copying the list
            }
            else
            {
                t->ListUsers = nullptr;
            }
        }

        else
        {
            AVLNode* oldNode = t;

            if (t->left != nullptr)
                t = t->left;
            else
                t = t->right;

            delete oldNode;

        }

        balance(t); // same as insertion
    }

    SLLforComplaints<Complaint>* DeleteusersInAVL(const T& x) {  //wrapper function

        SLLforComplaints<Complaint>* List = SearchComplaintsinAVL(x);
        RecursiveRemove(x, Root); //delete the avl node i.e the index only
        return List; //return the pointer to the list of complaints 
    }

    void RemoveComplaintFromSLL(Complaint complaint, T RemoveComplaintsFromSLL)
    {
        //look for the category first 
        if (RecursiveSearch(Root, RemoveComplaintsFromSLL))
        {
            SLLforComplaints<Complaint>* List = RecursiveSearch(Root, RemoveComplaintsFromSLL)->ListComplaints; //would be returning pointer to the sll
            List->RemoveComplaintsFromSLL(complaint); //would remove the pointer pointing to the UserID to remove
        }

    }
    void AVLDeletion(AVLNode*& t) //post order traversal
    {
        if (t)
        {
            AVLDeletion(t->left);
            AVLDeletion(t->right);
            delete t;
        }

    }

    ~AVLTreeGroupIndexonComplaints()
    {
        AVLDeletion(Root);
        Root = 0;
    }

};

template<typename T> //helper function
void Swap(T* arr, int first, int second)
{
    T temp = arr[first];
    arr[first] = arr[second];
    arr[second] = temp;
}

template<class T>
class PriorityQueue
{
private:
    T* heapArray;  // array having complaints
    int size;
    int capacity;

    void ReheapUp(int last)
    {
        int parent = (last - 1) / 2;

        while (last > 0 && (heapArray[last].GetPriority() < heapArray[parent].GetPriority() ||
            (heapArray[last].GetPriority() == heapArray[parent].GetPriority() &&
                heapArray[last].GetComplaintID() < heapArray[parent].GetComplaintID())))
        {

            Swap(heapArray, parent, last); //bubble up
            last = parent;
            parent = (last - 1) / 2;
        }
    }

    void ReheapDown(int cnode, int last)
    {
        int leftChild = 2 * cnode + 1;
        int rightChild = 2 * cnode + 2;
        int smallestChild = cnode;

        if (leftChild <= last && (heapArray[leftChild].GetPriority() < heapArray[smallestChild].GetPriority() ||
            (heapArray[leftChild].GetPriority() == heapArray[smallestChild].GetPriority() &&
                heapArray[leftChild].GetComplaintID() < heapArray[smallestChild].GetComplaintID()))) {
            smallestChild = leftChild;
        }

        if (rightChild <= last && (heapArray[rightChild].GetPriority() < heapArray[smallestChild].GetPriority() ||
            (heapArray[rightChild].GetPriority() == heapArray[smallestChild].GetPriority() &&
                heapArray[rightChild].GetComplaintID() < heapArray[smallestChild].GetComplaintID()))) {
            smallestChild = rightChild;
        }


        if (smallestChild != cnode)
        {
            Swap(heapArray, cnode, smallestChild); //bubble down
            ReheapDown(smallestChild, last);
        }
    }

public:

    PriorityQueue(int _capacity = 100) { //default constructor
        size = 0;
        capacity = _capacity;
        heapArray = new T[capacity];

    }

    void RegisterComplaint(const Complaint& AddComplaint)
    {

        heapArray[size] = AddComplaint;
        ReheapUp(size);

        ++size;

    }

    T ServiceComplaint()
    {
        T Top = heapArray[0];  // top complaint would be the one having most priority

        heapArray[0] = heapArray[size - 1];
        --size;
        ReheapDown(0, size - 1);

        return Top;
    }


    bool isEmpty()
    {
        return (size == 0);
    }

    void PrintAllComplaintsRegistered()
    {
        cout << "The following complaints have been registered:" << endl << endl;
        for (int i = 0; i < size; ++i)
        {
            cout << i + 1 << ". " << heapArray[i];
            cout << endl << "------------------------------" << endl;
        }
    }

    void IncreasePriority(int complaintid) //changes priority to 0 so its processed first 
    {
        int index = -1;
        bool found = false;

        for (int i = 0; i < size && !found; ++i)
        {
            if (heapArray[i].GetComplaintID() == complaintid)
            {
                index = i;
                found = true;
            }
        }

        if (!found)
        {
            cout << "Complaint not found " << endl;
            return;
        }

        heapArray[index].SetPriority(0);  //highest priority
        ReheapUp(index);
    }

    ~PriorityQueue() {
        if (heapArray)
            delete[]heapArray;
        heapArray = 0;
    }
};

class CustomerServiceModule //contains all users and their complaints
{
private:
    UserList* MyUsersList; //user list containing all information of users
    PriorityQueue<Complaint>* UserComplaints; //a priority queue of complaints
    AVLTreeGroupIndexonComplaints<int> GrpIndexTreeUsersOnComplaints; //an avl tree of indexes user having complaints
    AVLTreeGroupIndexonComplaints<string> GrpIndexTreeCountriesOnComplaints;//an avl tree of indexes countries having complaints

public:

    CustomerServiceModule() {
        MyUsersList = new UserList;
        UserComplaints = new PriorityQueue<Complaint>;
    }

    void InsertUser(int _UserID, string _name, string _email, string _country, string _type) {
        MyUsersList->InsertInList(_UserID, _name, _email, _country, _type);
    }

    void PrintUsers() {
        MyUsersList->PrintList();
    }

    void SearchUserID(int _ID) {
        MyUsersList->SearchUserByID(_ID);
    }

    void DeleteUserID(int _ID) {
        MyUsersList->DeleteUserByID(_ID);
    }

    void SearchUserName(string _name) {
        MyUsersList->SearchUserByName(_name);
    }

    bool DeleteUserName(string _name) {
        return (MyUsersList->DeleteUserByName(_name));
    }

    void SearchUserEmail(string _email) {
        MyUsersList->SearchUserByEmail(_email);
    }

    bool DeleteUserEmail(string _email) {
        return (MyUsersList->DeleteUserByEmail(_email));
    }

    void SearchUsersByCountry(string _country) {
        MyUsersList->SearchUsersByCountry(_country);
    }

    void  DeleteUsersByCountry(string _country) {
        MyUsersList->DeleteUserByCountry(_country);
    }

    void SearchUsersByType(string _type) {
        MyUsersList->SearchUsersByType(_type);
    }

    void DeleteUsersByType(string _type) {
        MyUsersList->DeleteUserByType(_type);
    }

    void RegisterComplaint(int _ComplaintID, int _UserID, string _complaint)
    {
        if (MyUsersList->CheckIfUserExists(_UserID))
        {
            string type = MyUsersList->ReturnTypeOfUser(_UserID);
            string country = MyUsersList->ReturnCountryOfUser(_UserID);
            Complaint NewComplaint = Complaint(_ComplaintID, _UserID, _complaint, type, country); //make new complaint
            cout << "The following complain has been registered: " << endl;

            cout << NewComplaint; //print the new complaint

            UserComplaints->RegisterComplaint(NewComplaint);

            GrpIndexTreeUsersOnComplaints.Insert(_UserID, NewComplaint); //Insert in both trees
            GrpIndexTreeCountriesOnComplaints.Insert(country, NewComplaint);
            cout << endl;
        }
        else
            cout << "Complaint cannot be registered as User is not registered" << endl;
    }

    void ServiceComplain()
    {
        if (UserComplaints->isEmpty())
        {
            cout << "No more complaints to be serviced" << endl;
        }
        else
        {
            cout << "The following complain has been serviced: " << endl;

            Complaint Service = UserComplaints->ServiceComplaint();

            cout << Service;

            GrpIndexTreeUsersOnComplaints.RemoveComplaintFromSLL(Service, Service.GetUserID()); //Remove from both trees
            GrpIndexTreeCountriesOnComplaints.RemoveComplaintFromSLL(Service, Service.GetUserCountry());
            cout << endl;
        }
    }

    void PrintAllComplaintsByUser(int User_ID)
    {
        SLLforComplaints<Complaint>* AllComplains = GrpIndexTreeUsersOnComplaints.SearchComplaintsinAVL(User_ID);
        if (AllComplains) //if user exists
        {
            if (AllComplains->PrintSLL() == false) //if no complaint 
            {
                cout << "No Complaints registered by this User" << endl;
            }
        }
        else
        {
            cout << "User not found" << endl;
        }
    }

    void PrintAllComplaintsOfCountry(string country)
    {

        SLLforComplaints<Complaint>* AllComplains = GrpIndexTreeCountriesOnComplaints.SearchComplaintsinAVL(country);
        if (AllComplains) //if country exists
        {
            if (AllComplains->PrintSLL() == false) //if no complaint
            {
                cout << "No Complaints registered in this country" << endl;
            }
        }
        else
        {
            cout << "Country not found" << endl;
        }
    }

    void PrintAllComplaintsRegistered()
    {
        UserComplaints->PrintAllComplaintsRegistered();
    }

    void IncreasePriority(int complaintid)
    {
        UserComplaints->IncreasePriority(complaintid);
    }

    ~CustomerServiceModule() {
        if (MyUsersList)
        {
            delete MyUsersList;
            MyUsersList = 0;
        }
        if (UserComplaints)
        {
            delete UserComplaints;
            UserComplaints = 0;
        }
    }
};

int main()
{

    // Question 1 Functionalities 

    CustomerServiceModule MyCustomerService;
    MyCustomerService.InsertUser(42, "Ali", "ali@gmail.com", "India", "Gold");
    MyCustomerService.InsertUser(25, "Ahmad", "ayk@gmail.com", "Pakistan", "Platinum");
    MyCustomerService.InsertUser(77, "Ghayas", "ghayas@gmail.com", "India", "Silver");
    MyCustomerService.InsertUser(93, "Nihaal", "nihaaldurrani@gmail.com", "India", "Gold");
    MyCustomerService.InsertUser(12, "Nayab", "nayab@gmail.com", "Pakistan", "Gold");



    cout << "Printing All Users: " << endl << endl;
    MyCustomerService.PrintUsers();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    int ID1 = 93;
    cout << "Searching User ID: " << ID1 << endl;
    MyCustomerService.SearchUserID(ID1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    int ID2 = 95;
    cout << "Searching User ID: " << ID2 << endl;
    MyCustomerService.SearchUserID(ID2);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    int ID3 = 42;
    cout << "Deleting User ID: " << ID3 << endl << endl;
    MyCustomerService.DeleteUserID(ID3);

    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    cout << "Printing All Users: " << endl << endl;
    MyCustomerService.PrintUsers();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    //Question 2 Functionalities


    //Username
    string name1 = "Nihaal";
    cout << "Searching User Name: " << name1 << endl;
    MyCustomerService.SearchUserName(name1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string name2 = "Nihaal";

    cout << "Deleting User Name: " << name2 << endl << endl;
    if (!MyCustomerService.DeleteUserName(name2))
        cout << "User not found" << endl;

    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    cout << "Searching User: " << name2 << endl;
    MyCustomerService.SearchUserName(name2);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    //Email
    string email1 = "ayk@gmail.com";
    cout << "Searching User Name: " << email1 << endl;
    MyCustomerService.SearchUserEmail(email1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string email2 = "ayk@gmail.com";
    cout << "Deleting User Name: " << email2 << endl << endl;
    if (!MyCustomerService.DeleteUserEmail(email2))
        cout << "User not found" << endl;

    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    cout << "Searching User: " << email2 << endl;
    MyCustomerService.SearchUserEmail(email2);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    int ID4 = 53;
    cout << "Inserting Another User with ID: " << ID4;

    MyCustomerService.InsertUser(ID4, "Maeen", "maeen@gmail.com", "India", "Silver");
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    cout << "Printing all users:" << endl << endl;
    MyCustomerService.PrintUsers();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    //Question 3 Functionalities


    //Countries

    string country1 = "India";
    cout << "Searching all Users of Country " << country1 << endl;
    MyCustomerService.SearchUsersByCountry(country1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    string country2 = "India";
    cout << "Deleting all Users of Country " << country2 << endl;
    MyCustomerService.DeleteUsersByCountry(country2);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string country3 = "India";
    cout << "Searching all Users of Country " << country3 << endl;
    MyCustomerService.SearchUsersByCountry(country3);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    int ID5 = 53;
    cout << "Deleting User ID " << ID5 << endl;
    MyCustomerService.DeleteUserID(ID5);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    string country4 = "India";
    cout << "Searching all Users of Country " << country4 << endl;
    MyCustomerService.SearchUsersByCountry(country4);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    // Types
    string type1 = "Gold";
    cout << "Searching all Users of Type " << type1 << endl;
    MyCustomerService.SearchUsersByType(type1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string type2 = "Gold";
    cout << "Deleting all Users of Type " << type2 << endl;
    MyCustomerService.DeleteUsersByType(type2);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string type3 = "Platinum";
    cout << "Searching all Users of Type " << type3 << endl;
    MyCustomerService.SearchUsersByType(type3);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    //Question 4 functionalities

    cout << "Printing Users: " << endl << endl;
    MyCustomerService.PrintUsers();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.RegisterComplaint(57, 93, "Very slow service");
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.RegisterComplaint(23, 77, "I don't like this service");
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.RegisterComplaint(65, 25, "It stucks a lot");
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    MyCustomerService.RegisterComplaint(59, 93, "boring");
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.PrintAllComplaintsRegistered();

    int UserID6 = 93;
    cout << "All Complaints Registered By UserID: " << UserID6 << endl << endl;
    MyCustomerService.PrintAllComplaintsByUser(UserID6);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;


    int ComplaintID = 23;
    cout << "Increasing the priority of ComplaintID: " << ComplaintID << endl << endl;
    MyCustomerService.IncreasePriority(ComplaintID);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.ServiceComplain();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    MyCustomerService.ServiceComplain();
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string country7 = "Pakistan";
    cout << "All complaints registered in country " << country7 << " are: " << endl << endl;
    MyCustomerService.PrintAllComplaintsOfCountry(country7);

    return 0;


}