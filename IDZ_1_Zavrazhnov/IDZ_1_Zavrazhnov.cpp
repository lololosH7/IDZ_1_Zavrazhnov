#include <iostream>

using namespace std;

struct List_Node {
    int data;
    List_Node* previous;
    List_Node* next;
};

List_Node* Initialization_List() {
    return nullptr;
}

List_Node* Append_Sorted(List_Node* head, int value) {
    List_Node* New_Node = new List_Node;
    New_Node->data = value;
    New_Node->previous = nullptr;
    New_Node->next = nullptr;

    if (!head) {
        New_Node->next = New_Node;
        New_Node->previous = New_Node;
        return New_Node;
    }

    List_Node* Current_Node = head;

    do {
        if (value > Current_Node->data) {
            break;
        }
        Current_Node = Current_Node->next;
    } while (Current_Node != head);

    New_Node->previous = Current_Node->previous;
    New_Node->next = Current_Node;
    Current_Node->previous->next = New_Node;
    Current_Node->previous = New_Node;

    if (value > head->data) {
        return New_Node;
    }
    else {
        return head;
    }
}

List_Node* List_Combination(List_Node* First_List, List_Node* Second_List) {
    List_Node* Combined_List = nullptr;

    if (First_List) {
        List_Node* Current_First = First_List;
        do {
            Combined_List = Append_Sorted(Combined_List, Current_First->data);
            Current_First = Current_First->next;
        } while (Current_First != First_List);
    }

    if (Second_List) {
        List_Node* Current_Second = Second_List;
        do {
            Combined_List = Append_Sorted(Combined_List, Current_Second->data);
            Current_Second = Current_Second->next;
        } while (Current_Second != Second_List);
    }

    return Combined_List;
}

List_Node* Delete_Element_Before(List_Node* head, int value) {
    if (!head) return nullptr;

    List_Node* Current_Node = head;
    List_Node*New_Head = head;

    do {
        if (Current_Node->data == value) {
            List_Node* Delete_Node = Current_Node->previous;

            if (Delete_Node == Current_Node) {
                delete Delete_Node;
                return nullptr;
            }

            if (Delete_Node == New_Head) {
                New_Head = New_Head->next;
            }

            Delete_Node->previous->next = Delete_Node->next;
            Delete_Node->next->previous = Delete_Node->previous;

            delete Delete_Node;

            Current_Node = Current_Node->next;
            continue;
        }

        Current_Node = Current_Node->next;

    } while (Current_Node != New_Head);

    return New_Head;
}

List_Node* Delete_All_Element(List_Node* head, int value) {
    if (!head) return nullptr;

    List_Node* Current_Node = head;
    List_Node* New_Head = head;

    bool Flag = false;

    do {
        List_Node* Next_Node = Current_Node->next;

        if (Current_Node->data == value) {
            if (Current_Node->next == Current_Node) {
                delete Current_Node;
                return nullptr;
            }

            if (Current_Node == New_Head) {
                New_Head = Current_Node->next;
            }

            Current_Node->previous->next = Current_Node->next;
            Current_Node->next->previous = Current_Node->previous;
            delete Current_Node;
            Flag = true;
        }

        Current_Node = Next_Node;
    } while (Current_Node != New_Head || Flag && Current_Node->data == value);

    return New_Head;
}

void Print_List(List_Node* head) {
    if (!head) {
        cout << "Not element in list" << endl;
        return;
    }

    List_Node* Current_Node = head;

    cout << "Head to tail: " << endl;
    do {
        cout << Current_Node->data << " ";
        Current_Node = Current_Node->next;
    } while (Current_Node != head);

    // Current_Node = head->previous;
    // cout << "Tail to head: " << endl;
    // do {
    //     cout << "[DATA: " << Current_Node->data << "], " << endl;
    //     Current_Node = Current_Node->previous;
    // } while (Current_Node != head->previous);

    cout << endl;
}

void Clean_List(List_Node* head) {
    if (!head) {
        cout << "List deleted" << endl;
        return;
    }

    List_Node* Current_Node = head->next;

    while (Current_Node != head) {
        List_Node* Next_Node = Current_Node->next;
        delete Current_Node;
        Current_Node = Next_Node;
    }

    delete head;
    cout << "List deleted" << endl;
}

bool Find_Element(List_Node* head, int value) {
    if (!head) return false;

    List_Node* Current_Node = head;

    do {
        if (Current_Node->data == value) {
            return true;
        }
        Current_Node = Current_Node->next;
    } while (Current_Node != head);

    return false;
}

int main() {
    List_Node* First_List = Initialization_List();
    List_Node* Second_List = Initialization_List();

    for (int i = 0; i < 10; i++) {
        First_List = Append_Sorted(First_List, i * 7 % 8 + 3);
    }

    //First_List = Append_Sorted(First_List, 15);
    //First_List = Append_Sorted(First_List, 15);
    // First_List = Append_Sorted(First_List, 3);
    // First_List = Append_Sorted(First_List, 12);
    // First_List = Append_Sorted(First_List, 20);

    // Second_List = Append_Sorted(Second_List, 10);
    // Second_List = Append_Sorted(Second_List, 5);
    // Second_List = Append_Sorted(Second_List, 18);
    // Second_List = Append_Sorted(Second_List, 7);
    // Second_List = Append_Sorted(Second_List, 22);
    // Second_List = Append_Sorted(Second_List, 14);

    cout << "First List:" << endl;
    Print_List(First_List);

    First_List = Delete_Element_Before(First_List, 10);

    cout << "First List:" << endl;
    Print_List(First_List);

    cout << "Second List:" << endl;
    Print_List(Second_List);

    List_Node* Combined_List = List_Combination(First_List, Second_List);
    cout << "Combined List:" << endl;
    Print_List(Combined_List);

    Clean_List(First_List);
    Clean_List(Second_List);
    Clean_List(Combined_List);

    return 0;
}