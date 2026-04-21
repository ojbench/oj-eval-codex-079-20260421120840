#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v=0): val(v), next(nullptr) {}
};

struct LinkedList {
    Node* head; // dummy head
    int len;

    LinkedList(): head(new Node()), len(0) {}

    void initialize() {
        int n; if(!(cin>>n)) return; 
        vector<int> a(n);
        for(int i=0;i<n;i++) cin>>a[i];
        Node* cur=head;
        for(int x: a){
            Node* p=new Node(x);
            cur->next=p; cur=p; len++;
        }
    }

    // insert number x after i-th element (1-based). If i==0, insert at beginning.
    void insert(int i, int x) {
        if(i<0 || i>len) return; // guard
        Node* prev=head;
        for(int k=0;k<i;k++) prev=prev->next; // move to i-th node (prev)
        Node* p=new Node(x);
        p->next=prev->next;
        prev->next=p;
        len++;
    }

    // delete i-th element
    void erase(int i) {
        if(i<=0 || i>len) return;
        Node* prev=head;
        for(int k=1;k<i;k++) prev=prev->next;
        Node* del=prev->next;
        prev->next=del?del->next:nullptr;
        if(del) delete del;
        len--;
    }

    // swap nodes at positions (1,2), (3,4), ... in-place, O(1) extra
    void swap_pairs() {
        Node* prev=head;
        while(prev->next && prev->next->next){
            Node* a=prev->next;
            Node* b=a->next;
            // prev -> a -> b -> t
            a->next=b->next;
            b->next=a;
            prev->next=b;
            prev=a;
        }
    }

    // move first i nodes back by x positions (i and x valid, guaranteed not out of range)
    // Example: a1 a2 a3 a4 a5, move first 2 back by 2 => a3 a4 a1 a2 a5
    // This is equivalent to cutting prefix [1..i] and inserting it after position i+x
    void moveback(int i, int x) {
        if(i<=0 || i>len || x==0) return;
        // find last of prefix i: node pi, and node before it p0
        Node* p0=head; // before first
        Node* pi=head; // will end at i-th
        for(int k=0;k<i;k++) pi=pi->next; // i-th
        // cut segment [1..i]
        Node* seg_head=head->next; // first real node
        Node* seg_tail=pi; // i-th
        Node* after_seg=pi->next; // node at i+1
        // If i == len, moving back x is effectively rotate left by i? But statement guarantees valid
        // Cut
        head->next=after_seg;

        // find insertion position: after position i+x (in the original numbering before move),
        // but after cutting, positions shift left by i for tail part. We need to insert after node at position x in remaining list starting from after_seg.
        // Better: we can walk from head to the node after which to insert: position x in the remaining (since prefix cut). That makes result correct.
        Node* insert_after=head; // position 0
        for(int k=0;k<x;k++) insert_after=insert_after->next; // move x steps into remaining

        // insert segment after insert_after
        seg_tail->next=insert_after->next;
        insert_after->next=seg_head;
    }

    int query(int i) {
        if(i<=0 || i>len) return 0; // undefined; but constraints should give valid
        Node* p=head->next;
        for(int k=1;k<i;k++) p=p->next;
        return p->val;
    }

    void printAll() {
        Node* p=head->next; bool first=true;
        while(p){
            if(!first) cout<<' ';
            cout<<p->val; first=false; p=p->next;
        }
        cout<<"\n";
    }

    void ClearMemory() {
        Node* p=head;
        while(p){ Node* nxt=p->next; delete p; p=nxt; }
        head=nullptr; len=0;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    LinkedList List;
    int m, op, i, x;
    List.initialize();
    if(!(cin>>m)){
        List.ClearMemory();
        return 0;
    }
    while(m--){
        cin>>op;
        if(op==1){
            cin>>i>>x; List.insert(i,x);
        }else if(op==2){
            cin>>i; List.erase(i);
        }else if(op==3){
            List.swap_pairs();
        }else if(op==4){
            cin>>i>>x; List.moveback(i,x);
        }else if(op==5){
            cin>>i; cout<<List.query(i)<<"\n";
        }else if(op==6){
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}

