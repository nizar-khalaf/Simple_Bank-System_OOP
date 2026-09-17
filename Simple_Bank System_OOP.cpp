#include <iostream>
#include "clsLoginScreen.h"
#include "clsTransferScreen.h"
#include "clsBankClient.h"


using namespace std;



int main()
{
	while (true)
	{ 
		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}
	}

	

	//system("pause>0");
	return 0;
	
}


