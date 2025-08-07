#include <iostream>
#include <cstdlib>
#include <ctime>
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

//Hash Table for User ID Indexes

template<class T>
class UniversalHashTable
{
private:
    class HashItem
    {
    public:

        T PtrToNode;
        int status; //0 means empty,1 means deleted and 2 means set
        int key; 

        HashItem() {
            PtrToNode = 0;
            status = 0;
            key = 0;
        }

        HashItem(T _PtrToNode, int _status, int _key) {
            PtrToNode = _PtrToNode;
            status = _status;
            key = _key;
        }

        ~HashItem() {
            //does nothing
        }
    };


    int HashFunc1(int _key)  { //universal hash function
        return (((a * _key + b) % p) % tableSize);
    }

    int HashFunc2(int _key, int i) { //hash function 2 for collision
        return (HashFunc1(_key) + i * (p - (_key % p)) % tableSize);
    }

    int ReturnPrimeLessThanTableSize(int val)  { //for finding p for the universal hash function
        int i = val - 1;

        for (;i >= 2;i--)
        {
            if (CheckPrime(i))
                return i;
        }

        return -1;
    }

    bool CheckPrime(int val) { //helper function

        if (val < 2)
            return false;

        for (int i = 2;i < val;i++)
        {
            if (val % i == 0)
                return false;
        }

        return true;
    }

    HashItem* hashArray; //array of hashitems 
    int a; //a>0
    int b; //b<p
    int p; //prime number 
    int tableSize;
    int currSize;

public:

    UniversalHashTable(int _tableSize = 100)
    {
        tableSize = _tableSize;
        currSize = 0;

        hashArray = new HashItem[_tableSize];

        for (int i = 0;i < _tableSize;i++)
        {
            hashArray[i] = HashItem(); //set empty all initially
        }

        p = ReturnPrimeLessThanTableSize(_tableSize); //any prime number less than table size 
        srand(time(0));
        a = (rand() % (tableSize - 1)) + 1;// a must be greater than 0
        b = (rand() % tableSize) % p; //b must be less than p
    }

    void InsertInHashTable(int _key, T _PointerToNode) 
    {
        int Index = HashFunc1(_key);

        if (currSize < tableSize)
        {
            if (hashArray[Index].status == 0 || hashArray[Index].status == 1)  // no collision
            {

                hashArray[Index].status = 2;
                hashArray[Index].PtrToNode = _PointerToNode;
                hashArray[Index].key = _key;
                currSize++;
            }
            else //resolve collision
            {
                int j = 1;
                while (hashArray[Index].status == 2)
                {
                    Index = HashFunc2(_key, j);
                    j++;
                }

                hashArray[Index].status = 2;
                hashArray[Index].PtrToNode = _PointerToNode;
                hashArray[Index].key = _key;
                currSize++;

            }
        }

        else
            return;
    }

    T SearchInHashTable(int _key) {

        int Index = HashFunc1(_key);

        if (hashArray[Index].status== 2)  // index is filled  
        {
            if (hashArray[Index].key == _key) //the key is found
                return hashArray[Index].PtrToNode;
            else
            {
                int j = 1;
                while (hashArray[Index].status == 2) //search for the key
                {
                    Index = HashFunc2(_key, j);
                    if (hashArray[Index].key == _key)
                        return hashArray[Index].PtrToNode;
                    j++;
                }

            }
            
        }
       

        return 0;
    }

    void RemoveFromHashTable(int _key) {
        int Index = HashFunc1(_key);
        bool Found = false;

        if (hashArray[Index].status == 2) //index is filled 
        {
            if (hashArray[Index].key == _key) //found
            {
                hashArray[Index].status = 1; //set status to deleted
                hashArray[Index].PtrToNode = 0;
                hashArray[Index].key = 0;
                Found = true;
                currSize--;
            }
            else
            {
                int j = 1;

                while (hashArray[Index].status == 2 && Found == false)
                {
                    Index = HashFunc2(_key, j);

                    if (hashArray[Index].key == _key) //found
                    {
                        hashArray[Index].status = 1; //set status to deleted
                        hashArray[Index].PtrToNode = 0;
                        hashArray[Index].key = 0;
                        Found = true;
                        currSize--;
                    }

                    j++;
                }

            }

        }
       
    }

    ~UniversalHashTable()
    {
        if (hashArray)
            delete[]hashArray;
    }

};

template<class I> //I would be my iterator pointing to the DLL Node
class SLL
{
private:
    class SLLNode //Each SLLNode contains an iterator
    {
    public:
        string val;
        I PointerToNode; //iterator pointing to the dll node
        SLLNode* next;

        SLLNode(I _PointerToNode, SLLNode* _next = nullptr, string _value = "0") : PointerToNode(_PointerToNode), next(_next)
        {
            val = _value;
        }

        ~SLLNode() 
        {
            next = 0;
        }
    };

    SLLNode* head;
    SLLNode* tail;

public:

    SLL() 
    { //empty contructor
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

    bool isEmpty() {
        if (head->next == tail)
            return true;
        return false;
    }

    string ReturnCountryIndexOfSLL()
    {
        return (head->next->PointerToNode.GetCountry());
    }

    string ReturnTypeIndexOfSLL()
    {
        return (head->next->PointerToNode.GetType());
    }

    void InsertAtStart(I PointerToNodeToInsert,string data) { //I would be my iterator pointing to the dll node

        if (head->next == tail)
        {
            SLLNode* temp = new SLLNode(PointerToNodeToInsert, tail, data);
            head->next = temp;
        }
        else
        {
            SLLNode* temp = new SLLNode(PointerToNodeToInsert, head->next, data);
            head->next = temp;
        }
    }

    I SearchUserNameinSLL(string UserName) {

        if (head->next == tail)
        {
            return nullptr;
        }

        for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
        {
            if (temp->PointerToNode != nullptr)
            {
                if (temp->PointerToNode.GetUserName() == UserName)
                    return temp->PointerToNode;
            }
        }
       
        return 0;
    }

    bool DeleteUserNameinSLL(string UserName)  {
        
        if (head->next == tail)
        {
            return false;
        }

        SLLNode* prev = head;  
      
        for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
        {
            if (temp->PointerToNode != nullptr)
            {
                if (temp->PointerToNode.GetUserName() == UserName)
                {
                   
                    prev->next = temp->next;  
                    delete temp;  
                    return true;  
                }
            }
                prev = temp; 
        }

        return false; 
    }

    void RemoveUserIDFromSLL(int UserID) //Remove the UserID from the SLL
    {
        if (head->next == tail)
        {
            return;
        }

        SLLNode* prev = head;

        for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
        {
            if (temp->PointerToNode != nullptr)
            {
                if (temp->PointerToNode.GetUserID() == UserID)
                {

                    prev->next = temp->next;
                    delete temp;
                    return;
                    
                }
            }
            
            prev = temp;
        }
    }

     I SearchEmailinSLL(string email) {
         if (head->next == tail)
         {
             return nullptr;
         }

         for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
         {
             if (temp->PointerToNode != nullptr)
             {
                 if (temp->PointerToNode.GetEmail() == email)
                     return temp->PointerToNode;
             }
         }

         return 0;
     }

     bool DeleteEmailinSLL(string email)  {

        
         if (head->next == tail)
         {
             return false;
         }

         SLLNode* prev = head;  

        
         for (SLLNode* temp = head->next; temp != tail; temp = temp->next)
         {
             if (temp->PointerToNode != nullptr)
             {
                 if (temp->PointerToNode.GetEmail() == email)
                 {

                     prev->next = temp->next;
                     delete temp;
                     return true;
                 }
             }

             prev = temp;
         }
         return false;  
     }

     void DeleteSLL()
     {
         SLLNode* temp = 0;

         while (head != 0)
         {
             temp = head;
             head = head->next;
             delete temp;
         }

         //make an empty SLL at its place now 

         head = new SLLNode(0, nullptr); //dummy nodes
         tail = new SLLNode(0, nullptr);
         head->next = tail;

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

//Hash Table for Email and UserName Indexes

template<class I>
class ChainHashTable
{
private:
    class HashItems
    {
    public:
        SLL<I>* SLLUsers;  //an SLL of Iterators Pointing to DLL Nodes
        
        HashItems()
        {
            SLLUsers = new SLL<I>;
            
        }

        ~HashItems() {

        }
    };

    unsigned int ChainHashVal(const string& key, int size)
    {
        unsigned int index = 0;
        for (char ch : key)
        {
            index = (37 * index) + ch;
        }
        return index % size;
    }

    HashItems* hashArray;
    int CurrSize;
    int tableSize;
public:

    ChainHashTable(int _tableSize = 100)
    {
        CurrSize = 0;
        tableSize = _tableSize;
        hashArray = new HashItems[_tableSize];
        for (int i = 0;i < _tableSize;i++)
        {
            hashArray[i] = HashItems(); //set empty all initially
        }
    }

    void InsertInChainHashTable(string data, I PtrToNode)
    {
        if (CurrSize < tableSize)
        {
            int Index = ChainHashVal(data, tableSize);
            hashArray[Index].SLLUsers->InsertAtStart(PtrToNode, data);
            
            CurrSize++;
        }
        else
            return;
    }

    I SearchUserNameInChainHashTable(string data)
    {
        int Index = ChainHashVal(data,tableSize);
        
        return hashArray[Index].SLLUsers->SearchUserNameinSLL(data);
        
    }

    bool DeleteUserNameFromChainHashTable(string data)
    {
        int Index = ChainHashVal(data, tableSize);
        
        if (hashArray[Index].SLLUsers->DeleteUserNameinSLL(data))
            return true;

          return false;
    }

    I SearchEmailInChainHashTable(string data)
    {
        int Index = ChainHashVal(data, tableSize);
       
        return hashArray[Index].SLLUsers->SearchEmailinSLL(data);
        
    }

    bool DeleteEmailFromChainHashTable(string data)
    {
        int Index = ChainHashVal(data, tableSize);
        
        if (hashArray[Index].SLLUsers->DeleteEmailinSLL(data))
            return true;
           
         return false;
    }

    ~ChainHashTable()
    {
        if (hashArray)
            delete[]hashArray;
    }
};

//Hash Table For Countries
template<class I>
class LinearHashTable
{
private:
    class HashItem
    {
    public:
        int status;//0 means empty,1 means deleted and 2 means filled
        SLL<I>* SLLUsers; //SLL would contain a List of Iterators pointing to DLL Nodes

        HashItem()
        {
            status = 0;
            SLLUsers = new SLL<I>;
        }

        ~HashItem()
        {

        }
    };

    unsigned int LinearHashVal(const string& key, int size)
    {
        unsigned int index = 0;
        for (char ch : key)
        {
            index = (37 * index) + ch;
        }
        return index % size;
    }

  
    int GetNextIndexLinearHash(int key,int i)
    {
        return ((key + i) % tableSize);
    }

   
    HashItem* hashArray;
    int tableSize;
    int currSize;
public:

    LinearHashTable(int capacity=100)
    {
        hashArray = new HashItem[capacity];
        tableSize = capacity;
        currSize = 0;
        for (int i = 0;i < capacity;i++)
        {
            hashArray[i] = HashItem();
        }
    }

    void InsertCountryInLinearHashTable(string data,I PointerToNode) //Insertion of Country
    {
        int Index = LinearHashVal(data, tableSize);

        if (currSize < tableSize)
        {
            if (hashArray[Index].status == 0 || hashArray[Index].status == 1) //no collision .. empty list
            {
                hashArray[Index].status = 2; //means occupied now
                hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);
            }
            else if (hashArray[Index].status == 2) //if occupied
            {
                if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to insert
                {
                    if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                    {
                        hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);
                    }
                    else //search for a new index with no collision
                    {
                        int j = 1;
                        while (hashArray[Index].status == 2)
                        {
                            Index = GetNextIndexLinearHash(LinearHashVal(data, tableSize), j);
                            j++;
                        }

                        hashArray[Index].status = 2;
                        hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);

                    }
                }
            }
        }
        else
        {
            return;
        }
    }

    SLL<I>* SearchCountryInLinearHashTable(string data) //Searching of Country
    {
        int Index = LinearHashVal(data, tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                {
                    return hashArray[Index].SLLUsers;
                }
                else //search the entire hash table
                {
                    int j = 1;
                    while (hashArray[Index].status == 2)
                    {
                        Index = GetNextIndexLinearHash(LinearHashVal(data, tableSize), j);
                        if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                        {
                            if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                            {
                                return hashArray[Index].SLLUsers;
                            }
                        }
                        j++;
                    }

                }
            }
        }
       

        return nullptr;
    }

    bool DeleteCountryInLinearHashTable(string data) //Deletion of Country
    {
        int Index = LinearHashVal(data, tableSize);

        if (hashArray[Index].status == 2 ) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                {
                    hashArray[Index].SLLUsers->DeleteSLL();//delete that sll
                    
                    hashArray[Index].status = 1; //set deleted status
                    return true;
                }
            }
        }
        else //search the entire hash table
        {
                 int j = 1;
                 while (hashArray[Index].status == 2)
                 {
                     Index = GetNextIndexLinearHash(LinearHashVal(data, tableSize), j);
                     if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                     {
                         if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                         {
                             hashArray[Index].SLLUsers->DeleteSLL();//delete that sll
                             hashArray[Index].status = 1; //set deleted status
                             return true;
                         }
                     }
                     j++;
                 }
                 
        }

        return false;
      
    }

    void RemoveUserFromLinearHashTable(string data, int UserID) //Remove From SLL after User ID is deleted 
    {
        int Index = LinearHashVal(data, tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnCountryIndexOfSLL())
                {
                    hashArray[Index].SLLUsers->RemoveUserIDFromSLL(UserID); //remove that user id from that sll

                    if (hashArray[Index].SLLUsers->isEmpty()) //in case our entire sll has been deleted then set the status of that index to deleted
                    {
                        hashArray[Index].status = 1; //set deleted status
                    }


                }
            }
        }

    }
    
    ~LinearHashTable()
    {
        if (hashArray)
            delete[]hashArray;
    }

};

//Hash Table for Types
template<class T>
class QuadraticHashTable
{
private:
    class HashItem
    {
    public:
        int status;//0 means empty,1 means deleted and 2 means filled
        SLL<T>* SLLUsers;

        HashItem()
        {
            status = 0;
            SLLUsers = new SLL<T>;
        }

        ~HashItem()
        {

        }
    };

    unsigned int QuadraticHashVal(const string& key, int size)
    {
        unsigned int index = 0;
        for (char ch : key)
        {
            index = (37 * index) + ch;
        }
        return index % size;
    }


    int GetNextIndexQuadraticHash(int key, int i)
    {
        return ((key + i*i) % tableSize);
    }


    HashItem* hashArray;
    int tableSize;
    int currSize;
public:

    QuadraticHashTable(int capacity = 100)
    {
        hashArray = new HashItem[capacity];
        tableSize = capacity;
        currSize = 0;
        for (int i = 0;i < capacity;i++)
        {
            hashArray[i] = HashItem();
        }
    }

    void InsertTypeInQuadraticHashTable(string data, T PointerToNode) //Insertion of Type
    {
        int Index = QuadraticHashVal(data, tableSize);

        if (currSize < tableSize)
        {
            if (hashArray[Index].status == 0 || hashArray[Index].status == 1) //no collision .. empty list
            {
                hashArray[Index].status = 2; //means occupied now
                hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);
            }
            else if (hashArray[Index].status == 2) //if occupied
            {
                if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to insert
                {
                    if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                    {
                        hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);
                    }
                    else //search for a new index with no collision
                    {
                        int j = 1;
                        while (hashArray[Index].status == 2)
                        {
                            Index = GetNextIndexQuadraticHash(QuadraticHashVal(data, tableSize), j);
                            j++;
                        }

                        hashArray[Index].status = 2;
                        hashArray[Index].SLLUsers->InsertAtStart(PointerToNode, data);

                    }
                }
            }
        }
        else
        {
            return;
        }
    }

    SLL<T>* SearchTypeInQuadraticHashTable(string data) //Searching Type
    {
        int Index = QuadraticHashVal(data, tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                {
                    return hashArray[Index].SLLUsers;
                }
                else //search the entire hash table
                {
                    int j = 1;
                    while (hashArray[Index].status == 2)
                    {
                        Index = GetNextIndexQuadraticHash(QuadraticHashVal(data, tableSize), j);
                        if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                        {
                            if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                            {
                                return hashArray[Index].SLLUsers;
                            }
                        }
                        j++;
                    }

                }
            }
        }
       

        return nullptr;
    }

    bool DeleteTypeInQuadraticHashTable(string data) //Deleting Type
    {
        int Index = QuadraticHashVal(data, tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                {
                    hashArray[Index].SLLUsers->DeleteSLL();//delete that sll

                    hashArray[Index].status = 1; //set deleted status
                    return true;
                }

                else //search the entire hash table
                {
                    int j = 1;
                    while (hashArray[Index].status == 2)
                    {
                        Index = GetNextIndexQuadraticHash(QuadraticHashVal(data, tableSize), j);
                        if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                        {
                            if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                            {
                                hashArray[Index].SLLUsers->DeleteSLL();//delete that sll
                                hashArray[Index].status = 1; //set deleted status
                                return true;
                            }
                        }
                        j++;
                    }

                }

            }
        }
        
        return false;


    }

    void RemoveUserFromQuadraticHashTable(string data, int UserID) //Remove the User from SLL after User ID is deleted
    {
        int Index = QuadraticHashVal(data, tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].SLLUsers->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].SLLUsers->ReturnTypeIndexOfSLL())
                {
                    hashArray[Index].SLLUsers->RemoveUserIDFromSLL(UserID); //remove that user id from that sll

                    if (hashArray[Index].SLLUsers->isEmpty()) //in case our entire sll has been deleted then set the status of that index to deleted
                    {
                        hashArray[Index].status = 1; //set deleted status
                    }


                }
            }
        }

    }


    ~QuadraticHashTable()
    {
        if (hashArray)
            delete[]hashArray;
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

        int GetUserID()
        {
            return current->MyUser->GetUserID();
        }
        string GetUserName() 
        {
            return current->MyUser->GetUserName();
        }

        string GetEmail()
        {
            return current->MyUser->GetEmail();
        }

        string GetCountry()
        {
            return current->MyUser->GetCountry();
        }

        string GetType()
        {
            return current->MyUser->GetType();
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

    UniversalHashTable<listiterator> HashTableUserID; // Hashing User Ids using Universal Hash Function
    ChainHashTable<listiterator>HashTableUserName; // Hashing Usernames using Chaining Technique
    ChainHashTable<listiterator> HashTableEmail; //Hashing Emails using Chaining Technique
    LinearHashTable<listiterator>HashTableCountries; //Hashing Countries using Linear Probing
    QuadraticHashTable<listiterator>HashTableType; //Hashing Types using Quadratic Probing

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

    UserList(int capacity) : HashTableUserID(capacity),HashTableUserName(capacity),HashTableEmail(capacity),HashTableCountries(capacity),HashTableType(capacity)
    { //default constructor
        head = new Node(0, 0, 0);
        tail = new Node(0, 0, 0);
        head->next = tail;
        tail->previous = head;
    }

    string ReturnTypeOfUser(int _ID) {
        Iterator Search = HashTableUserID.SearchInHashTable(_ID);
        return (Search.current->MyUser->GetType());
    }

    string ReturnCountryOfUser(int _ID) {
        Iterator Search = HashTableUserID.SearchInHashTable(_ID);
        return (Search.current->MyUser->GetCountry());
    }

    void InsertAtStart(Node* nodeptr) //insert at start of dll
    {
        Node* newNode = nodeptr;
        Node* prev = head;
        Node* next = head->next;

        newNode->previous = head;
        newNode->next = next;
        head->next = newNode;
        next->previous = newNode;
    }

    bool CheckIfUserExists(int UserID)
    {
        Iterator Search = HashTableUserID.SearchInHashTable(UserID);
        Node* Ptr = Search.current;
        if (Ptr)
            return true;
        else
            return false;
    }
    

    void InsertInList(int UserID, string name, string email, string country, string type)
    {
        User* NewUser = new User(UserID, name, email, country, type); //make new user

        Node* UserinList = new Node(NewUser);//make a DLL node

        Iterator Pointer(UserinList); //make an iterator pointing to that node

        HashTableUserID.InsertInHashTable(UserID, Pointer); //insert in all respective hash tables

        HashTableUserName.InsertInChainHashTable(name, Pointer);

        HashTableEmail.InsertInChainHashTable(email, Pointer);

        HashTableCountries.InsertCountryInLinearHashTable(country, Pointer);

        HashTableType.InsertTypeInQuadraticHashTable(type, Pointer);

        InsertAtStart(UserinList); //insert at start of list in case of empty list
        
    }

    Node* SearchAndReturnNodeWithUsername(string name) //search in dll worst case
    {
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetUserName() == name)
                return temp;
        }
        return 0; //not found
    }

    Node* SearchAndReturnNodeWithEmail(string email) //search in dll worst case
    {
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetEmail() == email)
                return temp;
        }
        return 0; //not found
    }

    bool SearchAndPrintAllNodesWithCountry(string country) //search in dll worst case
    {
        bool Found = false;
        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetCountry() == country)
            {
                Found = true;

            }
        }

        if (Found == false) // if not found after traversing dll then no corresponding index in both the hash table and the dll
        
            return false;

        for (Node* temp = head->next;temp != tail;temp = temp->next) //else if found in the dll search in worst case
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

    bool SearchAndPrintAllNodesWithType(string type) //search in dll worst case
    {
        bool Found = false;


        for (Node* temp = head->next;temp != tail;temp = temp->next)
        {
            if (temp->MyUser->GetType() == type)
            {
                Found = true;

            }
        }

        if (Found == false) //if found after traversing dll
        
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

  
    void SearchUserByID(int UserID) //search in user id hash table to register complaints of the user if he exists
    {
        Iterator Search = HashTableUserID.SearchInHashTable(UserID);

        Node* Ptr = Search.current;
        if (Ptr)
        {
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

    void SearchUserByName(string name)//if index of name doesnt exist in hash table it will traverse the dll list in O(n) time
    {
        Iterator Search = HashTableUserName.SearchUserNameInChainHashTable(name); //best case time

        Node* Ptr = Search.current;

        if (Ptr)
        {
            cout << *(Ptr->MyUser);
        }
        else
        {
            if (SearchAndReturnNodeWithUsername(name))
            {
                Node* ptr = SearchAndReturnNodeWithUsername(name); //traverses entire dll in worst case time
                cout << "Not Found in Hash Table. Searching in User List: " << endl;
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

    void SearchUserByEmail(string email) // /if index of email  doesnt exist in hash table it will traverse the dll list in O(n) time
    {

        Iterator Search = HashTableEmail.SearchEmailInChainHashTable(email); //best case time

        Node* Ptr = Search.current;
        if (Ptr)
        {
 
            cout << *(Ptr->MyUser);
        }
        else
        {
            if (SearchAndReturnNodeWithEmail(email)) //search in dll
            {
                Node* ptr = SearchAndReturnNodeWithEmail(email); //traverses entire dll in worst case time
                cout << "Not Found in Hash Table. Searching in User List: " << endl;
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

    void SearchUsersByCountry(string country) //traverse dll worst case
    {
        SLL<Iterator>* Nodes = HashTableCountries.SearchCountryInLinearHashTable(country);
        if (Nodes == 0) //if index not found in the hasthtable
        {
            cout << "Not Found in Hash Table.Searching in User List:" << endl;
            if (SearchAndPrintAllNodesWithCountry(country)) //not found in the dll either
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
           
            if (!Nodes->PrintSLL()) //if sll is empty in the hash table
                cout << "No Users belong to this country" << endl;
        }

    }

    void SearchUsersByType(string type) //traverse dll worst case
    {
        SLL<Iterator>* Nodes = HashTableType.SearchTypeInQuadraticHashTable(type);
        if (Nodes == 0) //if index not found in the hasthtable
        {
            cout << "Not Found in Hash Table.Searching in User List:" << endl;
            if (SearchAndPrintAllNodesWithType(type)) //not found in the dll either
            {
                //traverses the entire dll and prints
            }
            else
            {
                cout << "No Users have this type" << endl;
            }
        }
        else
        {

            if (!Nodes->PrintSLL()) //if sll is empty in the hash table
                cout << "No Users have this type" << endl;
        }
    }

  void DeleteUserByCountry(string country)
    {

      if (!HashTableCountries.DeleteCountryInLinearHashTable(country))//only delete the index,not the user
          cout << "Country not found" << endl;


    }

    void DeleteUserByType(string type)
    {
        if (!HashTableType.DeleteTypeInQuadraticHashTable(type))//only delete the index,not the user
            cout << "Type not found" << endl;

    }


    void DeleteUserByID(int UserID) //user will also be deleted in the dll
    {
        
        Iterator Pointer = HashTableUserID.SearchInHashTable(UserID);
        Node* Ptr = Pointer.current; //Ptr is the node we want to delete


        if (Ptr)
        {
            HashTableUserID.RemoveFromHashTable(UserID);  //when user id is deleted remove user from all the hash tables as well
            HashTableEmail.DeleteEmailFromChainHashTable(Ptr->MyUser->GetEmail());
            HashTableUserName.DeleteUserNameFromChainHashTable(Ptr->MyUser->GetUserName());
            HashTableCountries.RemoveUserFromLinearHashTable(Ptr->MyUser->GetCountry(), UserID);
            HashTableType.RemoveUserFromQuadraticHashTable(Ptr->MyUser->GetType(), UserID);
            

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
        if(HashTableUserName.DeleteUserNameFromChainHashTable(name)) //just delete the index ..do not delete the dll node here
          return true;
        return false;
    }

    bool DeleteUserByEmail(string email)
    {

        if (HashTableEmail.DeleteEmailFromChainHashTable(email)) //just delete the index ..do not delete the dll node here
           return true;
        return false;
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
        if (head->next == tail)
        {
            SLLNode* temp = new SLLNode(ComplainToInsert, tail);
            head->next = temp;
        }
        else
        {
            SLLNode* temp = new SLLNode(ComplainToInsert, head->next);
            head->next = temp;
        }
    }

    bool isEmpty()
    {
        if (head->next == tail)
            return true;
        return false;
    }

    int ReturnUserIDIndexOfSLL()
    {
        return (head->next->PointerToComplaint->GetUserID());
    }

    string ReturnUserCountryIndexOfSLL()
    {
        return (head->next->PointerToComplaint->GetUserCountry());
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

    void DeleteSLLForComplaints()
    {
        SLLNode* temp = 0;
        while (head != 0)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
        //create new empty list
        head = new SLLNode;
        tail = new SLLNode;
        head->next = tail;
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


template<typename T>//T could be either my id or my type
class HashTableComplaintsUserIDs
{
private:
    class HashItems
    {
    public:
       
       
        SLLforComplaints<Complaint>* ListComplaints;
        
        T val;
        int status; //0 means empty,1 means deleted and 2 means filled 

        HashItems()
        {
            ListComplaints = new SLLforComplaints<Complaint>;
            status = 0;
            val = 0;
        }

        ~HashItems()
        {

        }
    };

    int HashFunc1(int _key) ///universal hash function
    {
        return (((a * _key + b) % p) % tableSize);
    }

    int HashFunc2(int _key, int i) //hash function 2 to resolve collision
    {
        return (HashFunc1(_key) + i * (p - (_key % p)) % tableSize);
    }

    int ReturnPrimeLessThanTableSize(int val) { //finding p for the universal hash function
        int i = val - 1;

        for (;i >= 2;i--)
        {
            if (CheckPrime(i))
                return i;
        }

        return -1;
    }

    bool CheckPrime(int val)  { //helper function
        if (val < 2)
            return false;

        for (int i = 2;i < val;i++)
        {
            if (val % i == 0)
                return false;
        }

        return true;
    }

    HashItems* hashArray;
    int a; //a>0
    int b; //b<p
    int p; //prime number 
    int tableSize;
    int currSize;
public:

    HashTableComplaintsUserIDs(int capacity)
    {
        tableSize = capacity;
        currSize = 0;
        hashArray = new HashItems[capacity];
        for (int i = 0;i < capacity;i++)
        {
            hashArray[i] = HashItems();
        }

        p = ReturnPrimeLessThanTableSize(tableSize); //any prime number less than table size 
        srand(time(0));
        a = (rand() % (tableSize - 1)) + 1;// a must be greater than 0
        b = (rand() % tableSize) % p; //b must be less than p
    }

    void InsertHashTableComplaintsUserIDs(T _key, Complaint complaint)
    {
        if (currSize < tableSize)
        {
            int Index = HashFunc1(_key);

            if (hashArray[Index].status == 0 || hashArray[Index].status == 1) //no collision .. empty list
            {
                hashArray[Index].status = 2; //means occupied now
                hashArray[Index].ListComplaints->InsertAtStart(complaint);
                hashArray[Index].val = _key;
                currSize++;
            }
            else if (hashArray[Index].status == 2) //if occupied
            {
                if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to insert
                {
                    if (_key == hashArray[Index].ListComplaints->ReturnUserIDIndexOfSLL())
                    {
                        hashArray[Index].ListComplaints->InsertAtStart(complaint);
                        hashArray[Index].val = _key;
                        currSize++;
                    }
                    else //search for a new index with no collision
                    {
                        int j = 1;
                        while (hashArray[Index].status == 2)
                        {
                            Index = HashFunc2(_key, j);
                            j++;
                        }

                        hashArray[Index].status = 2;
                        hashArray[Index].ListComplaints->InsertAtStart(complaint);
                        hashArray[Index].val = _key;
                        currSize++;

                    }
                }
            }
        }
        else
        {
            return;
        }
    }

    SLLforComplaints<Complaint>* SearchUserIDInLinearHashTable(int data)
    {
        int Index = HashFunc1(data);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].ListComplaints->ReturnUserIDIndexOfSLL())
                {
                    return hashArray[Index].ListComplaints;
                }

                else //search the entire hash table
                {
                    int j = 1;
                    while (hashArray[Index].status == 2)
                    {
                        Index = HashFunc2(data, j);
                        if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                        {
                            if (data == hashArray[Index].ListComplaints->ReturnUserIDIndexOfSLL())
                            {
                                return hashArray[Index].ListComplaints;
                            }
                        }
                        j++;
                    }

                }
            }
        }
        

        return nullptr;
    }

    void RemoveComplaintFromSLLUserIDs(Complaint complaint, T _UserID) //after complaint is service then remove it from the sll
    {
        
        //look for the category first 
        if (SearchUserIDInLinearHashTable(_UserID))
        {
            SLLforComplaints<Complaint>* List = SearchUserIDInLinearHashTable(_UserID);
            List->RemoveComplaintsFromSLL(complaint); //would remove the pointer pointing to the UserID to remove
           
                
        }

    }
    ~HashTableComplaintsUserIDs()
    {
        if (hashArray)
            delete[]hashArray;
    }
    
};

template<typename T>
class HashTableComplaintsCountries
{
private:
    class HashItems
    {
    public:
       

        SLLforComplaints<Complaint>* ListComplaints;

        T val;

        int status; //0 means empty,1 means deleted and 2 means filled 

        HashItems()
        {
            ListComplaints = new SLLforComplaints<Complaint>;
            status = 0;

        }

        ~HashItems()
        {

        }

    };

    unsigned int HashVal(const string& key, int size)
    {
        unsigned int index = 0;
        for (char ch : key)
        {
            index = (37 * index) + ch;
        }
        return index % size;
    }

    int GetNextIndexHash(int key, int i)
    {
        return ((key + i) % tableSize);
    }
    int tableSize;
    int currSize;
    HashItems* hashArray;

public:

    HashTableComplaintsCountries(int capacity)
    {
        tableSize = capacity;
        currSize = 0;
        hashArray = new HashItems[capacity];
        for (int i = 0;i < capacity;i++)
        {
            hashArray[i] = HashItems();
        }

    }

    void InsertHashTableComplaintsCountries(T _key, Complaint complaint)
    {
        int Index = HashVal(_key, tableSize);
        if (currSize < tableSize)
        {

            if (hashArray[Index].status == 0 || hashArray[Index].status == 1) //no collision .. empty list
            {
                hashArray[Index].status = 2; //means occupied now
                hashArray[Index].ListComplaints->InsertAtStart(complaint);
                hashArray[Index].val = _key;
                currSize++;
            }
            else if (hashArray[Index].status == 2) //if occupied
            {
                if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to insert
                {
                    if (_key == hashArray[Index].ListComplaints->ReturnUserCountryIndexOfSLL())
                    {
                        hashArray[Index].ListComplaints->InsertAtStart(complaint);
                        hashArray[Index].val = _key;
                        currSize++;
                    }
                    else //search for a new index with no collision
                    {
                        int j = 1;
                        while (hashArray[Index].status == 2)
                        {
                            Index = GetNextIndexHash(HashVal(_key, tableSize), j);
                            j++;
                        }

                        hashArray[Index].status = 2;
                        hashArray[Index].ListComplaints->InsertAtStart(complaint);
                        hashArray[Index].val = _key;
                        currSize++;

                    }
                }
            }
        }
        else
        {
            return;
        }
    }

    SLLforComplaints<Complaint>* SearchHashTableCountriesComplaints(T data)
    {
        int Index = HashVal(data,tableSize);

        if (hashArray[Index].status == 2) //if occupied check if  the index is the same
        {
            if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
            {
                if (data == hashArray[Index].ListComplaints->ReturnUserCountryIndexOfSLL())
                {
                    return hashArray[Index].ListComplaints;
                }

                else //search the entire hash table
                {
                    int j = 1;
                    while (hashArray[Index].status == 2)
                    {
                        Index = GetNextIndexHash(HashVal(data, tableSize), j);
                        if (!(hashArray[Index].ListComplaints->isEmpty())) //if sll is not empty we check if the index is the same as the one we want to delete
                        {
                            if (data == hashArray[Index].ListComplaints->ReturnUserCountryIndexOfSLL())
                            {
                                return hashArray[Index].ListComplaints;
                            }
                        }
                        j++;
                    }

                }

            }
        }
        
        return nullptr;
    }

    void RemoveComplaintFromSLLCountry(Complaint complaint, T country)
    {
        //look for the category first 
        if (SearchHashTableCountriesComplaints(country))
        {
            SLLforComplaints<Complaint>* List = SearchHashTableCountriesComplaints(country);
            List->RemoveComplaintsFromSLL(complaint); //would remove the pointer pointing to the UserID to remove
        }

    }
    ~HashTableComplaintsCountries()
    {
        if (hashArray)
            delete[]hashArray;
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
    HashTableComplaintsUserIDs<int> UserIDComplaints;
    HashTableComplaintsCountries<string> CountryComplaints;
  
public:

    CustomerServiceModule(int capacity): UserIDComplaints(capacity), CountryComplaints(capacity)
    {
        MyUsersList = new UserList(capacity);
        UserComplaints = new PriorityQueue<Complaint>;
    }

    void InsertUser(int _UserID, string _name, string _email, string _country, string _type) 
    {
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

            UserIDComplaints.InsertHashTableComplaintsUserIDs(_UserID, NewComplaint);
            CountryComplaints.InsertHashTableComplaintsCountries(country, NewComplaint);
          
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

            UserIDComplaints.RemoveComplaintFromSLLUserIDs(Service, Service.GetUserID()); //Remove Complaints from the Hash Tables
            CountryComplaints.RemoveComplaintFromSLLCountry(Service, Service.GetUserCountry());
           
            cout << endl;
        }
    }

    void PrintAllComplaintsByUser(int User_ID)
    {
        SLLforComplaints<Complaint>* AllComplains = UserIDComplaints.SearchUserIDInLinearHashTable(User_ID);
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

        SLLforComplaints<Complaint>* AllComplains = CountryComplaints.SearchHashTableCountriesComplaints(country);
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

    CustomerServiceModule MyCustomerService(53);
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
    cout << "Searching User Email: " << email1 << endl;
    MyCustomerService.SearchUserEmail(email1);
    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    string email2 = "ayk@gmail.com";
    cout << "Deleting User Email: " << email2 << endl << endl;
    if (!MyCustomerService.DeleteUserEmail(email2))
        cout << "User not found" << endl;

    cout << endl << endl;
    cout << "---------------------------------------------" << endl;

    cout << "Searching User Email: " << email2 << endl;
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


    //// Types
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

    string type4 = "Gold";
    cout << "Searching all Users of Type " << type4 << endl;
    MyCustomerService.SearchUsersByType(type4);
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

   
   

    MyCustomerService.PrintAllComplaintsRegistered();
    cout << "---------------------------------------------" << endl;


    string country7 = "India";
    cout << "All complaints registered in country " << country7 << " are: " << endl << endl;
    MyCustomerService.PrintAllComplaintsOfCountry(country7);

    return 0;


}