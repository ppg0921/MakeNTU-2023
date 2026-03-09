#include<Wire.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

class Node {
  public:
    String value;
    Node* next;
};

class Queue {
  private:
    Node* head;  // Pointer to the head node of the queue
    Node* tail;  // Pointer to the tail node of the queue
    int size;  // Number of elements currently in the queue
  
  public:
    Queue() {
        head = NULL;
        tail = NULL;
        size = 0;
    }
  
    // Method to add an element to the tail of the queue
    void enqueue(String value) {
        Node* newNode = new Node();
        newNode->value = value;
        newNode->next = NULL;
      
        if (tail == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }
    // Method to remove and return the head element of the queue
    String dequeue() {
        if (head == NULL) {
            // The queue is empty
            return "";
        }
      
        Node* temp = head;
        String value = head->value;
      
        if (head == tail) {
            head = NULL;
            tail = NULL;
        } else {
            head = head->next;
        }
      
        delete temp;
        size--;
      
        return value;
    }
  
    // Method to check if the queue is empty
    bool isEmpty() {
        return (size == 0);
    }
  
    // Method to return the number of elements in the queue
    int getSize() {
        return size;
    }
};

String Esp_data = "";
String to_Esp = "";
String LCDtime = "time: ";
String LCDweather = "";

Queue ActionQueue;
int DrugDrop[6] = {};
int DrugGive[6] = {};

void setup() {
  Wire.begin(8);                /* join i2c bus with address 8 */ // for slave
  Wire.onReceive(receiveEvent); /* register receive event */
  Wire.onRequest(requestEvent); /* register request event */
  Serial.begin(9600);           /* start serial for debug */
}
void loop() {
  delay(100);
}
// function that executes whenever data is received from master
void receiveEvent(int howMany) {
  Esp_data = "";
  while (0 <Wire.available()) {
    char c = Wire.read();      /* receive byte as a character */
    Esp_data += c;
    delay(10);           /* print the character */
  }
  // to_Esp = "";
  if(Esp_data[0] == 'b' && Esp_data[1]=='i')
  {
    
  }
  if(Esp_data == "ch")
  {
    while(!ActionQueue.isEmpty())
    {
      String nowAction = ActionQueue.dequeue();
      to_Esp += nowAction;
      if(nowAction == "dd")
      {
        for(int i=0; i<6; i++)
          to_Esp += char(DrugDrop[i]);
      }
    }
    else
    {
      to_Esp = "nt";
    }
  }
}
// function that executes whenever data is requested from master
void requestEvent() {
  to_Esp+="!";
  char* to_Esp_in_char = to_Esp.c_str();
  Wire.write(to_Esp_in_char.c_str());  /*send String on request */
}