#include <iostream>
#include <string.h>
using namespace std;
// khai bao cau truc du lieu
struct D{
 	int d, m,y;
 };
struct SV{
	char maSV[10];
	char HTen[50];
	int GTinh; // 0:nam, 1: nu
	D NSinh;
	char DChi[100];
	char lop[12];
	char khoa[7];
};
struct Node{
	SV data;
	Node *link;
 };
struct List{
	Node *first;
	Node *last;
};
void Init(List &l){
	l.first = l.last = NULL;
}
Node* taoNode(SV sv){
	Node*p = new Node;
	p->data = sv;
	p->link = NULL;
	return p;
}
// nhap, in theo thu tu tang dan, them 1 sv moi theo thu tu
// so sanh MSSV
void InsertOrder(List &l, SV sv){
	Node* p = taoNode(sv);
	if ( l.first == NULL || strcmp(p->data.maSV, l.first->data.maSV)<0){
		p->link = l.first;
		l.first = p;
		if(l.last == NULL) l.last = p;
		return;
	}
	// tim vi tri thich hop de chen
	Node* current = l.first;
	while (current->link != NULL && strcmp(current->link->data.maSV, p->data.maSV) <0){
		current=current->link;
	}
	p->link = current->link;
	current->link=p;
	if(p->link == NULL) l.last = p;
	
}
// so sanh ngay sinh
bool SSDate(D n1, D n2){
	return (n1.d == n2.d && n1.m == n2.m && n1.y == n2.y);
}
// in ra va xoa
void tlap(List &l){
	bool found = false;
	Node* i = l.first;
	while (i != NULL){
	Node* j = i->link;
	bool trunglap = false;
	while(j != NULL){
	if(SSDate(i->data.NSinh, j->data.NSinh)){
		trunglap = true;
		break;
	}	
	j=j->link;
	}
	if(trunglap){
		found = true;
		D targetD = i->data.NSinh;
		cout<<" Tim thay trung ngay sinh: "<< targetD.d<<"/"<<targetD.m<< endl;
		// xoa cac node trung ngay sinh
		Node* curr = l.first;
		Node*prev = NULL;
		while (curr != NULL){
		if(SSDate(curr->data.NSinh, targetD)){
			Node* temp = curr;
			if(prev == NULL){ 
			l.first = curr->link;
			curr = l.first;
			} else{
				prev->link = curr->link;
				curr = prev->link;
			}
			delete temp;
		} else {
			prev = curr;
			curr = curr->link;
		}
	}
	i = l.first;
	} else {
		i = i->link;
	}
}
if (!found) cout<<" Khong thay sv tring ngay sinh"<<endl;
}
// ham xuat danh sach
void PrintList(List l){
for (Node* p = l.first; p != NULL; p = p->link){
	cout<<"["<<p->data.maSV<<"]"<< p->data.HTen<<" | "<< p->data.NSinh.d<<"/"<<p->data.NSinh.m<<endl;
}	
}
int main(){
	List ListSV;
	Init(ListSV);
    SV s1 = {"202414384", "Tran A", 1, {25,9,2006}, "NB", "ET1","SET"};	
    SV s2 = {"202415384", "Tran B", 0, {26,9,2006}, "NC", "ET1","SET"};	
    SV s3 = {"202414284", "Tran C", 1, {27,9,2006}, "ND", "ET1","SET"};	
    SV s4 = {"202414334", "Tran D", 0, {25,9,2006}, "NE", "ET1","SET"};	
    SV s5 = {"202484384", "Tran E", 1, {26,9,2006}, "NF", "ET1","SET"};	
    InsertOrder(ListSV, s1);
    InsertOrder(ListSV, s2);
    InsertOrder(ListSV, s3);
    InsertOrder(ListSV, s4);
    InsertOrder(ListSV, s5);
    cout << "Danh sach sau khi nhap (tang dan ma SV):" << endl;
    PrintList(ListSV);
    cout << "\nXu ly sinh vien cung ngay sinh:" << endl;
    tlap(ListSV);
    cout << "\nDanh sach cuoi cung:" << endl;
    PrintList(ListSV);
    return 0;
}






















