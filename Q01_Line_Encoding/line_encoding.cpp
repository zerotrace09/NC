#include <iostream>
#include <string>
using namespace std;
int main(){string b;cout<<"Binary input: ";cin>>b;for(char c:b)if(c!='0'&&c!='1')return cout<<"Invalid input\n",1;
string uni,polar,nrzi,ami,man,dman;char level='L',amiLevel='L',dm='H';
for(char c:b){uni+=c=='1'?"+ ":"0 ";polar+=c=='1'?"+ ":"- ";if(c=='1')level=level=='L'?'H':'L';nrzi+=level;nrzi+=' ';if(c=='1'){amiLevel=amiLevel=='H'?'L':'H';ami+=amiLevel;ami+=' ';}else ami+="0 ";man+=c=='1'?"L-H ":"H-L ";if(c=='0')dm=dm=='H'?'L':'H';dman+=dm;dm=dm=='H'?'L':'H';dman+=dm;dman+=' ';}
cout<<"Unipolar NRZ: "<<uni<<"\nPolar NRZ: "<<polar<<"\nNRZ-I: "<<nrzi<<"\nBipolar AMI: "<<ami<<"\nManchester: "<<man<<"\nDifferential Manchester: "<<dman<<"\n";}
