#include<iostream>
#include<cctype>
#include<cstdlib>
#include<vector>
#include<conio.h>
#include<windows.h>
using namespace std;
struct Car
{
	string companyName;
	string modelName;
	int modelYear;
	int regNo;
	string colour;
	int capacity;
	int price;
	bool rent;
	int rentPrice;
	string engineType;
	string transmission;
};

struct Customer
{
	string name;
	int age;
	int CNIC;
	int contactNo;
	string address;
	bool oldCustomer;
	string email;	
};

struct Employees
{
	string name;
	string fatherName;
	int age;	
	int CNIC;
	int contactNo;
	string education;
	string experience;
	string email;
	int ID;
};
void mainInterface(vector<Employees>&employeesV);
void customerPanel(vector<Car>&carV);
vector<Employees>employeesV;
vector<Customer>customerV;
vector<Car>carV;
string adminUser="Umair@1124";
char adminPass[]="Xavier Barlett";

void enterEmployee(vector<Employees>&employeesV)
{
	system("cls");
	cout<<"=======Entrance of An Employee======"<<endl;
	Employees E;
	cout<<"Enter Name of Employee:";
	cin>>E.name;
	cout<<"Enter Father's Name:";
	cin>>E.fatherName;
	cout<<"Enter CNIC No:";
	cin>>E.CNIC;
	cout<<"Enter Age:";
	cin>>E.age;
	cout<<"Enter Contact No:";
	cin>>E.contactNo;
	cout<<"Enter Education:";
	cin>>E.education;
	cout<<"Enter Experience of Work:";
	cin>>E.experience;
	cout<<"Enter Email:";
	cin>>E.email;
	cout<<"Enter ID of Employee:";
	cin>>E.ID;
	employeesV.push_back(E);
	cout<<"Employee successfully added...";
}

void showEmployees(vector<Employees>&employeesV)
{	
	system("cls");	
	cout<<"======Employees Details====== "<<endl;
	if(employeesV.size()==0)
	{
		cout<<"Currently No Employee Added in Database..."<<endl;
	}
	else{
	cout<<"--------------------------------------------------------------------------------"<<endl;	
	cout<<"Index\t\tName\t\tFather Name\tCNIC\t\tEducation\t\tExperience\t\tContact.No\tAge\tID\tEmail"<<endl;	
	cout<<"--------------------------------------------------------------------------------"<<endl;
	for(int i=0;i<employeesV.size();i++)
	{
		
		cout<<i+1<<"\t\t"<<employeesV[i].name<<"\t\t"<<employeesV[i].fatherName<<"\t\t"<<employeesV[i].CNIC<<"\t\t"<<employeesV[i].education<<"\t\t\t"<<employeesV[i].experience<<"\t\t\t"<<employeesV[i].contactNo<<"\t\t"<<employeesV[i].age<<"\t\t"<<employeesV[i].ID<<"\t\t"<<employeesV[i].email<<endl;
		cout<<endl;	
	}}
}

void searchEmployee(vector<Employees>employeesV)
{
	system("cls");
	cout<<"=====Searching of a Specific Employee======"<<endl;
	cout<<"Enter Name of Employee:";
	string name;
	cin>>name;
	bool flag=false;
	for(int i=0;i<employeesV.size();i++)
	{
		if(name==employeesV[i].name)
		{
		cout<<"Employee Found..."<<endl;
		cout<<"Name of Employee "<<i+1<<":"<<employeesV[i].name<<endl;
		cout<<"Father Name of Employee "<<i+1<<":"<<employeesV[i].fatherName<<endl;
		cout<<"CNIC of Employee "<<i+1<<":"<<employeesV[i].CNIC<<endl;
		cout<<"Education of Employee "<<i+1<<":"<<employeesV[i].education<<endl;
		cout<<"Experience of Employee "<<i+1<<":"<<employeesV[i].experience<<endl;
		cout<<"Contact No. of Employee "<<i+1<<":"<<employeesV[i].contactNo<<endl;
		cout<<"Age of Employee "<<i+1<<":"<<employeesV[i].age<<endl;
		cout<<"ID of Employee "<<i+1<<":"<<employeesV[i].ID<<endl;
		cout<<"Email of Employee "<<i+1<<":"<<employeesV[i].email<<endl;
		cout<<endl;	
		}
	}
	if(flag==false)
	cout<<"Employee Not Found..."<<endl;
}
void updateEmployee(vector<Employees>&employeesV)
{
	system("cls");
	cout<<"=======Data Updation Of Employee======"<<endl;
	cout<<"Enter Name of Employee:";
	string name;
	cin>>name;
	bool flag=false;
	for(int i=0;i<employeesV.size();i++)
	{
		if(name==employeesV[i].name)
		{
			cout<<"Upadate Details of Employee:"<<employeesV[i].name<<endl;
			cout<<"Enter Name of Employee:";
			cin>>employeesV[i].name;
			cout<<"Enter Father's Name:";
			cin>>employeesV[i].fatherName;
			cout<<"Enter CNIC No:";
			cin>>employeesV[i].CNIC;
			cout<<"Enter Age:";
			cin>>employeesV[i].age;
			cout<<"Enter Contact No:";
			cin>>employeesV[i].contactNo;
			cout<<"Enter Education:";
			cin>>employeesV[i].education;
			cout<<"Enter Experience of Work:";
			cin>>employeesV[i].experience;
			cout<<"Enter New ID of Employee:";
			cin>>employeesV[i].ID;
			cout<<"Enter Email of Employee:";
			cin>>employeesV[i].email;
			cout<<"Employee successfully added...";
			flag=true;
		}
	}
	if(flag==false)
	cout<<"Employee Not Found..."<<endl;	
}

void removeEmployee(vector<Employees>&employeesV)
{
	system("cls");
	cout<<"======Termination of An Employee======"<<endl;
	cout<<"Enter Name of Employee:";
	string name;
	cin>>name;
	bool flag=false;
	for(int i=0;i<employeesV.size();i++)
	{
		if(name==employeesV[i].name)
		{
			employeesV.erase(employeesV.begin()+i);
			cout<<"Employee successfully deleted from the database..."<<endl;
			flag=true;
		}
	}
	if(flag==false)
	cout<<"Employee Not Found..."<<endl;
}
void enterCar(vector<Car>&carV)
{
	system("cls");
	cout<<"=====Enter Car To Stock====="<<endl;
	Car C;
	cout<<"Enter Model Name:";
	cin>>C.modelName;
	cout<<"Enter Company Name:";
	cin>>C.companyName;
	cout<<"Enter Registration No:";
	cin>>C.regNo;
	cout<<"Enter Capacity of Car:";
	cin>>C.capacity;
	cout<<"Enter Colour of Car:";
	cin>>C.colour;
	cout<<"Enter Model Year:";
	cin>>C.modelYear;
	cout<<"Enter Price of Car:";
	cin>>C.price;
	cout<<"Enter Engine Type of Car (Diesel/Electric) :";
	cin>>C.engineType;
	cout<<"Enter Transmission Type of Car (Automatic/Manual) :";
	cin>>C.transmission;
	cout<<"Enter Rent Price of Car(in case it is available for rent):";
	cin>>C.rentPrice;
	cout<<"Is Car available for Rent(1 ==> Available for Rent) and (0 ==> Not For Rent Just For Sale):";
	cin>>C.rent;
	carV.push_back(C);
	cout<<"Car successfully added to stock..."<<endl;
}

void viewCars(vector<Car>&carV)
{
	system("cls");
	cout<<"======List of All Cars In Stock======"<<endl;
	for(int i=0;i<carV.size();i++)
	{
		cout<<"Name of Car "<<i+1<<":"<<carV[i].modelName<<endl;
		cout<<"Company of Car "<<i+1<<":"<<carV[i].companyName<<endl;
		cout<<"Capacity of Car "<<i+1<<":"<<carV[i].capacity<<endl;
		cout<<"Colour of Car "<<i+1<<":"<<carV[i].colour<<endl;
		cout<<"Model Year of Car "<<i+1<<":"<<carV[i].modelYear<<endl;
		cout<<"Price of Car "<<i+1<<":"<<carV[i].price<<endl;
		cout<<"Engine Type of Car "<<i+1<<":"<<carV[i].engineType<<endl;
		cout<<"Transmission Type of Car "<<i+1<<":"<<carV[i].transmission<<endl;
		cout<<"Available For Rent "<<i+1<<"(1 ==> Available for Rent) and (0 ==> Not For Rent Just For Sale):"<<carV[i].rent<<endl;
		cout<<"Rent of Car "<<i+1<<" (In case it is avilable for rent):"<<carV[i].rentPrice<<endl;
	}
}
void viewCarForRent(vector<Car>&carV)
{
	system("cls");
	cout<<"=====List Of All Cars Available For Rent======="<<endl;
	for(int i=0;i<carV.size();i++)
	{
		if(carV[i].rent==true)
		{
			cout<<"Name of Car :"<<carV[i].modelName<<endl;
			cout<<"Company of Car :"<<carV[i].companyName<<endl;
			cout<<"Capacity of Car :"<<carV[i].capacity<<endl;
			cout<<"Colour of Car :"<<carV[i].colour<<endl;
			cout<<"Engine Type of Car :"<<carV[i].engineType<<endl;
			cout<<"Transmission Type of Car :"<<carV[i].transmission<<endl;
			cout<<"Rent of Car :"<<carV[i].rentPrice<<endl;
		}
	}
}
void searchCar(vector<Car>&carV)
{
	system("cls");
	cout<<"=====Sarch For A Car======"<<endl;
	string name;
	bool flag=false;
	cout<<"Enter Model Name of Car:";
	cin>>name;
	for(int i=0;i<carV.size();i++)
	{
		if(carV[i].modelName==name)
		{
			cout<<"------Details of Car-------"<<endl;
			cout<<"Name of Car "<<i+1<<":"<<carV[i].modelName<<endl;
			cout<<"Company of Car "<<i+1<<":"<<carV[i].companyName<<endl;
			cout<<"Capacity of Car "<<i+1<<":"<<carV[i].capacity<<endl;
			cout<<"Colour of Car "<<i+1<<":"<<carV[i].colour<<endl;
			cout<<"Model Year of Car "<<i+1<<":"<<carV[i].modelYear<<endl;
			cout<<"Engine Type of Car "<<i+1<<":"<<carV[i].engineType<<endl;
			cout<<"Transmission Type of Car "<<i+1<<":"<<carV[i].transmission<<endl;
			cout<<"Price of Car "<<i+1<<":"<<carV[i].price<<endl;
			cout<<"Available For Rent "<<i+1<<"(1 ==> Available for Rent) and (0 ==> Not For Rent Just For Sale):"<<carV[i].rent<<endl;
			cout<<"Rent of Car "<<i+1<<" (In case it is avilable for rent):"<<carV[i].rentPrice<<endl;
		}
	}
	if(flag==false)
	cout<<"Car not found in stock..."<<endl;
}
void removeCar(vector<Car>& carV)
{
	system("cls");
	cout<<"======Removal of Car From Stock======="<<endl;
	string name;
	bool flag=false;
	cout<<"Enter Model Name of Car:";
	cin>>name;
	for(int i=0;i<carV.size();i++)
	{
		if(carV[i].modelName==name)
		{
			carV.erase(carV.begin()+1);
			cout<<"Car with model Name "<<name<<" is successfully removed from stock...";
			flag=true;
		}
	}
	if(flag=false)
	cout<<"Car not found in stock..."<<endl;
}

void adminPanel(vector<Employees>&employeesV,vector<Car>&carV)
{
	system("cls");
	string u,p;
	cout<<"\t-----------------------------------------------------------------";
	cout<<"\n\t\t   Please Enter Following Credentials\n\t\t        To Enter In Admin's Panel"<<endl;
	cout<<"\t-----------------------------------------------------------------"<<endl;
	cout<<"\tEnter Username:";
	cin>>u;
	cout<<"\tEnter Password:";
	cin.ignore();
	getline(cin,p);
	if(u==adminUser&&p==adminPass)
	{
	int choice;
	do{
	system("cls");	
	cout<<"============================="<<endl;
	cout<<"-----Administrator Panel-----"<<endl;
	cout<<"============================="<<endl;
	cout<<"1.View All Employees"<<endl;
	cout<<"2.Enter an Employee"<<endl;
	cout<<"3.Search an Employee"<<endl;
	cout<<"4.Update an Employee's Details"<<endl;
	cout<<"5.Remove an Employee"<<endl;
	cout<<"6.View All Cars In Stock"<<endl;
	cout<<"7.View All Cars For Rent"<<endl;
	cout<<"8.Enter Car to Stock"<<endl;
	cout<<"9.Search a Car:"<<endl;
	cout<<"10.Remove Car From Stock"<<endl;
	cout<<"11.Back to Main Interface"<<endl;
	cout<<"0.Exit From the System\n"<<endl;
	cout<<"Enter your choice:";
	cin>>choice;
	system("cls");
	switch(choice)
	{
		case 1:
			showEmployees(employeesV);
			break;
		case 2:
			enterEmployee(employeesV);		
			break;
		case 3:
			searchEmployee(employeesV);
			break;
		case 4:
			updateEmployee(employeesV);
			break;
		case 5:
			removeEmployee(employeesV);
			break;
		case 6:
			viewCars(carV);
			break;
		case 7:
			viewCarForRent(carV);
			break;	
		case 8:
			enterCar(carV);
			break;
		case 9:
			searchCar(carV);
			break;	
		case 10:
			removeCar(carV);
			break;				
		case 11:
			mainInterface(employeesV);
			break;
		case 0:
			exit(1);	
		default:
		cout<<"Invalid Entry..."<<endl;
		cout<<"Press any key to go back to Admin's Panel...'"<<endl;		
	}
	getch();
}while(choice!=0);}
else{
	cout<<"\nSorry!Invalid Username or Password."<<endl;
	cout<<"Please Enter Correct Credentials..."<<endl;
	getch();
	adminPanel(employeesV,carV);
	}
	
}
vector<int> searching(vector<Car>&carV,string mName,string cName)
{
	bool flag=false;
	vector<int>Indices;
	for(int i=0;i<carV.size();i++)
	{
		if(mName==carV[i].modelName)
		{
		Indices.push_back(i);
		flag=true;
		}
	}
	for(int i=0;i<carV.size();i++)
	{
		if(cName==carV[i].companyName)
		{
		Indices.push_back(i);
		flag=true;
		}
	}
	if(flag==false){
		cout<<"Vehicle with this Model Name NOT FOUND!!!"<<endl;	
	}
	return Indices;
}
void showDetails(vector<Car>&carV,vector<int>&searching)
{
	for(int i=0;i<carV.size();i++)
	{
		if(i==searching[i])
		{
			cout<<"------Details of Car-------"<<endl;
			cout<<"Name of Car :"<<carV[i].modelName<<endl;
			cout<<"Company of Car :"<<carV[i].companyName<<endl;
			cout<<"Capacity of Car :"<<carV[i].capacity<<endl;
			cout<<"Colour of Car :"<<carV[i].colour<<endl;
			cout<<"Model Year of Car :"<<carV[i].modelYear<<endl;
			cout<<"Engine Type of Car :"<<carV[i].engineType<<endl;
			cout<<"Transmission Type of Car :"<<carV[i].transmission<<endl;
			cout<<"Price of Car :"<<carV[i].price<<endl;
			cout<<"Available For Rent (1 ==> Available for Rent) and (0 ==> Not For Rent Just For Sale):"<<carV[i].rent<<endl;
			cout<<"Rent of Car (In case it is avilable for rent):"<<carV[i].rentPrice<<endl;
		}
	}
}
void sByModel(vector<Car>&carV)
{
	system("cls");
	cout<<"\n======Searching By Name======="<<endl;
	cout<<"Enter Model Name of Car:";
	string name;
	cin>>name;
	vector<int>temp=searching(carV,name,0);
	for(int i=0;i<temp.size();i++)
	{
		showDetails(carV,temp);
		cout<<endl;
	}
}
void sByCname(vector<Car>&carV)
{
	system("cls");
	cout<<"\n======Searching By Company Name======="<<endl;
	cout<<"Enter Company Name of Car:";
	string name;
	cin>>name;
	vector<int>temp=searching(carV,0,name);
	for(int i=0;i<temp.size();i++)
	{
		showDetails(carV,temp);
		cout<<endl;
	}
}
void  buyCar(vector<Car>&carV)
{
	system("cls");
	cout<<"=======Search Your Required Vehicle========"<<endl;
	int choice;
	cout<<"1.Search by Model Name"<<endl;
	cout<<"2.Search by Company Name"<<endl;
	cout<<"3.Search by Fuel Type"<<endl;
	cout<<"4.Search by Trasmission Type"<<endl;
	cout<<"5.Sort By Price"<<endl;
	cout<<"6.Back to Customer's Panel"<<endl;
	cout<<"7.Back to Main Interface"<<endl;
	cout<<"Enter Your Choice:";
	cin>>choice;
	switch(choice)
	{
		case 1:
			sByModel(carV);
			break;
		case 2:
			sByCname(carV);
			break;	
		case 6:
			customerPanel(carV);
			break;
		case 7:
		    mainInterface(employeesV);
			break;		
	}
}
void customerPanel(vector<Car>&carV)
{
	system("cls");
	int choice;
	do{	
	cout<<endl;
	cout<<"========================"<<endl;
	cout<<"|----Customer Panel----|"<<endl;
	cout<<"========================"<<endl;
	cout<<"1.Buy a Car"<<endl;
	cout<<"2.Rent a Car"<<endl;
	cout<<"3.Billing and Finance"<<endl;
	cout<<"4.Back to Main Interface"<<endl;
	cout<<"5.Exit From the System"<<endl;
	cout<<"Enter your choice:"<<endl;
	cin>>choice;
	system("cls");
	switch(choice)
	{
		case 1:
			buyCar(carV);
			break;
		case 4:
			mainInterface(employeesV);
			break;	
		case 5:
			exit(1);
		default:
			cout<<endl;
			cout<<"Inavlid Input!!!"<<endl;
			cout<<"Again Select an Option..."<<endl;	
	}	
	}while(choice>5);
}
void mainInterface(vector<Employees>&employeesV)
{
	system("cls");
	system("color 0F");
	cout<<"\n\n\n";
	cout<<"\t\t\t\t\t================================="<<endl;
	cout<<"\t\t\t\t\t|                               |"<<endl;
	cout<<"\t\t\t\t\t|     Shift and Drift AUTOS     |"<<endl;
	cout<<"\t\t\t\t\t|                               |"<<endl;
	cout<<"\t\t\t\t\t================================="<<endl;
	int choice;
	string d="Drive Beyond Thinking...";
	cout<<"\n\t\t\t\t\t";
	for(int i=0;i<d.length();i++)
	{
		Sleep(200);
		cout<<d[i];
	}
	cout<<"\n\t\t\t\t\t";
	string e="Welcome to the System";
	for(int i=0;i<d.length();i++)
	{
		Sleep(70);
		cout<<e[i];
	}
	cout<<"\n\n\n";
	cout<<"\t\t\t\t\t1.Admin's Panel"<<endl;
	cout<<"\t\t\t\t\t2.Customer's Panel"<<endl;
	cout<<"\t\t\t\t\tSelect a option:";
	cin>>choice;
	if(choice==1)
	{
		adminPanel(employeesV,carV);
	}
	else if(choice==2)
	{
		customerPanel(carV);
	}
	else
	{
		system("cls");
		cout<<"Invalid Option!!!"<<endl;
		cout<<"Please try again..."<<endl;
		cout<<"Press any key to return to Main Interafce,,,";
		getch();
		mainInterface(employeesV);
	}
}

int main()
{
	mainInterface(employeesV);
}
