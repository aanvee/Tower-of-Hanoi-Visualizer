#include<iostream>
using namespace std;
void towerofHanoi(int n , string from, string to, string auxiliary)
{
    if(n==1)
    {
        cout<<"Move disk "<<n<<" from "<<from<<" to "<<to<<endl;
        return;
    }
    towerofHanoi(n-1,from,auxiliary,to);
    cout<<"Move disk "<<n<<" from "<<from<<" to "<<to<<endl;
    towerofHanoi(n-1,auxiliary,to,from);

}
int main()
{
    int n ;
    cout<<"Total disk : ";
    cin>>n;
    towerofHanoi(n,"start disk ","destination ","Auxiliary");
    return 0;
}