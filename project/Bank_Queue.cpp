#include <iostream>
using namespace std;

const int MAX_CUSTOMERS = 100;
const int NUM_TELLERS = 3;


struct Customer{
   string first_Name;
   string last_Name ;
   int ticketNumber;

   Customer(){}

   Customer(string first_Name, string last_Name, int ticketNumber){
    this->first_Name =first_Name;
    this->last_Name = last_Name;
    this->ticketNumber = ticketNumber;
   }
};

struct TellerQueue {
    Customer queue[MAX_CUSTOMERS];
    int front;
    int rear;
    int nextTicket;

    TellerQueue() {
        front = 0;
        rear = 0;
        nextTicket = 1;
    }

bool isFull() {
    return rear == MAX_CUSTOMERS;
}

bool isEmpty() {
    return front == rear;
}
void enqueue(Customer c) {
    if (!isFull()) {
        queue[rear++] = c;
    } else {
        cout << "Queue is full for this teller!" << endl;
    }
}

void dequeue() {
    if (!isEmpty()) {
        for (int i = 0; i < rear - 1; i++) {
            queue[i] = queue[i + 1];
        }
        rear--;
    } else {
        cout << "Queue is already empty!" << endl;
    }
}

void display(int tellerID) {
    cout << "\n--- Teller " << tellerID + 1 << " Queue ---" << endl;
    if (isEmpty()) {
        cout << "Queue is empty.\n";
    } else {
        for (int i = front; i < rear; i++) {
            cout << "Name: " << queue[i].first_Name << " " << queue[i].last_Name << endl;
            cout << "Ticket: " << queue[i].ticketNumber << endl;
            cout << "--------------------------\n";
        }
    }
}
};
struct Prints {
    string jobName;
    int priority;
};

struct Node_print {
    Prints printer;
    Node_print* next;
};

struct Queue_print {
    Node_print* front;
    Node_print* rear;
    
    Queue_print() {
        front = rear = nullptr;
    }
};

TellerQueue tellers[NUM_TELLERS];

void createPrintInfo(Prints &printer) {
    cout << "Enter the job name: ";
    cin >> printer.jobName;
    if(printer.jobName == "Manager" || printer.jobName == "manager"){
        printer.priority=3;
    }else if(printer.jobName == "Teller" || printer.jobName == "teller"){
        printer.priority=2;
    }else{
        printer.priority=1;
    }
    
}

void createCustomer(Customer &c, int &ticketNum) {
    cout << "Enter your first name: ";
    cin >> c.first_Name;
    cout << "Enter your last name: ";
    cin >> c.last_Name;
    c.ticketNumber = ticketNum++;
}

void addPrintOrder(Queue_print* p) {
    Node_print* pr = new Node_print;
    createPrintInfo(pr->printer); 


    if (p->front == nullptr || pr->printer.priority > p->front->printer.priority) {
        pr->next = p->front;
        p->front = pr;
    } else {
        Node_print* temp = p->front;
        
        while (temp->next != nullptr && temp->next->printer.priority >= pr->printer.priority) {
            temp = temp->next;
        }
        pr->next = temp->next;
        temp->next = pr;
    }
    cout<<"Added successfully\n";
}

void processJobs(Queue_print* p) {
        Node_print *del = p->front;
        p->front = p->front->next;
        cout<<"-------------------------------------"<<endl;
        cout << "Job: " << del->printer.jobName << endl;
        cout<<" Priority: " << del->printer.priority << endl;
        cout<<"-------------------------------------"<<endl;
        delete del;

    
}

void displayQueue(Queue_print* q) {
    Node_print* temp = q->front;
    while (temp != nullptr) {
        cout<<"-------------------------------------"<<endl;
        cout << "Job: " << temp->printer.jobName << endl;
        cout<<" Priority: " << temp->printer.priority << endl;
        cout<<"-------------------------------------"<<endl;
        temp = temp->next;
    }
}

void addCustomer() {
    
    int minIndex = 0;
    int minSize = tellers[0].rear - tellers[0].front;
    for (int i = 1; i < NUM_TELLERS; i++) {
        int size = tellers[i].rear - tellers[i].front;
        if (size < minSize) {
            minSize = size;
            minIndex = i;
        }
    }

    Customer c;
    createCustomer(c, tellers[minIndex].nextTicket);
    tellers[minIndex].enqueue(c);

   
    cout << "\n--- Added to Teller " << minIndex + 1 << " ---" << endl;
    cout << "Name: " << c.first_Name << " " << c.last_Name << endl;
    cout << "Ticket: " << c.ticketNumber << endl;
    cout << "--------------------------\n";
}


void serveCustomer() {
    int tellerID;
    cout << "Enter teller number to serve (1-" << NUM_TELLERS << "): ";
    cin >> tellerID;

    if (tellerID < 1 || tellerID > NUM_TELLERS) {
        cout << "Invalid teller ID.\n";
        return;
    }

    int index = tellerID - 1;
    if (tellers[index].isEmpty()) {
        cout << "Queue is already empty!" << endl;
        return;
    }

    
    Customer served = tellers[index].queue[tellers[index].front];
    cout << "\n--- Serving Customer at Teller " << tellerID << " ---" << endl;
    cout << "Name: " << served.first_Name << " " << served.last_Name << endl;
    cout << "Ticket: " << served.ticketNumber << endl;
    cout << "--------------------------\n";


    tellers[index].dequeue();


    int remaining = tellers[index].rear - tellers[index].front;
    cout << "Remaining customers in Teller " << tellerID << ": " << remaining << endl;
}
void displayCurrentQueue(){
    for (int i = 0; i < NUM_TELLERS; i++) {
        tellers[i].display(i);
    }

}
void choose(  Queue_print *qp){
    int num;
    cout<<"Enter the number you want : \n"
        <<"1. Add Customer \n"
        <<"2. Serve Customer \n"
        <<"3.Display Customer \n"
        <<"4.Add Printing Element\n"
        <<"5. Process printing\n"
        <<"6.Display printer\n"
        <<"7.Exit\n";
    cin>>num;
    switch (num)
    {
    case 1:
          addCustomer( );
        break;
    case 2 :
        serveCustomer( );
        break;
    case 3:
        displayCurrentQueue();
       break;
       case 4:
       addPrintOrder(qp);
       break;
       case 5:
       processJobs(qp);
       break;
       case 6:
       displayQueue(qp);
       break;
       case 7 :
       cout<<"Thank you, good bye!!!";
       exit(0);
       break;
    default:
    cout<<"Invalid input.";
        break;
    }
}

int main(){
    char choice ;
    Queue_print qp;
    do{
        choose( &qp);
        cout<<"If You want to continue enter Y or y : ";
        cin>>choice;
    }while(choice == 'y' || choice =='Y');
     cout<<"Thank you, good bye!!!";
    return 0;
}