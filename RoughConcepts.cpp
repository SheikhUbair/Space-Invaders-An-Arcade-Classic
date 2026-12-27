#include<iostream>
using namespace std;

int main()
{
    int array [] = {4,3,5,1,2};

    cout << "Sorted list in Ascending order : " << endl;

    for(int i = 0 ; i<5 ; i++)
    {
        for(int j=0; j<5-i-1; j++)
        {
            if(array[j] > array[j+1])
            {
            int temp = array[j];
            array[j] = array[j+1];
            array[j+1] = temp;
            }
        }
    }

    for(int i=0 ; i<5 ;i++)
    {
        cout << array[i] << endl;
    }

    return 0;
}