#include <iostream>
using namespace std;

struct InformationAboutWork
{
    char* address = nullptr;
    size_t addressSize = 0;
    char* typeOfRepairWork = nullptr;
    size_t typeOfRepairWorkSize = 0;
    double cost = 0;
    double durationOfTheEvent = 0;
};

struct RepairBureau
{
    InformationAboutWork* informationArray = nullptr;
    size_t sizeinformationArray = 0;
    size_t position = 0;
};

void FillInformationAboutWork(InformationAboutWork& informationAboutWork, const char* adress, const char* typeOfRepairWork, double cost, double durationOfTheEvent);
void PrintInformationAboutWork(const InformationAboutWork& informationAboutWork);
void DeleteDynamicMemoryInformationAboutWork(InformationAboutWork& informationAboutWork);
void AddInformationAboutWorkToBureau(RepairBureau& repairBureau, const InformationAboutWork& informationAboutWork);
void AddInformationAboutWorkToBureau(RepairBureau& repairBureau, const char* adress, const char* typeOfRepairWork, double cost, double durationOfTheEvent);
void DeleteDynamicMemoryRepairBureau(RepairBureau& repairBureau);
void PrintBureauInfo(const RepairBureau& repairBureau);
void ChangeInformationAdress(InformationAboutWork& informationAboutWork, const char* adress);
void ChangeInformationType(InformationAboutWork& informationAboutWork, const char* typeOfRepairWork);
void ChangeInformationCost(InformationAboutWork& informationAboutWork, double cost);
void ChangeInformationDuration(InformationAboutWork& informationAboutWork, double durationOfTheEvent);
void SortByCost(RepairBureau& repairBureau);
void FindLongestWork(RepairBureau& repairBureau);
void GetWorksBelowCost(RepairBureau& repairBureau, double maxCost);
void GetWorksByAdress(RepairBureau& repairBureau, const char* adress);
void GetCostByAdress(RepairBureau& repairBureau, const char* adress);
bool DeleteInformationAboutWorkFromBureau(RepairBureau& repairBureau, int index);

int main()
{
    InformationAboutWork informationAboutWork;
    FillInformationAboutWork(informationAboutWork, "Zabolotnogo67", "Pochinka trybi", 550, 2);
    FillInformationAboutWork(informationAboutWork, "Sadova67", "Pochinka toilets", 350, 1.2);
    /*PrintInformationAboutWork(informationAboutWork);*/
    RepairBureau station;
    AddInformationAboutWorkToBureau(station, informationAboutWork);
    AddInformationAboutWorkToBureau(station, "Zabolotnogo67", "Pochinka chair", 450, 6);
    AddInformationAboutWorkToBureau(station, "Sadova67", "Painting car", 990, 3);
    AddInformationAboutWorkToBureau(station, "Sadova5", "Pochinka computer", 1000, 1.5);
    PrintBureauInfo(station);
    /*DeleteDynamicMemoryRepairBureau(station);
    PrintBureauInfo(station);*/
    /*SortByCost(station);*/
    /*PrintBureauInfo(station);*/
    /*FindLongestWork(station);
    GetWorksBelowCost(station, 520);
    GetWorksByAdress(station, "Sadova67");
    GetCostByAdress(station, "Sadova67");
    GetCostByAdress(station, "Zabolotnogo67");*/
    DeleteInformationAboutWorkFromBureau(station, 2);
    PrintBureauInfo(station);

    DeleteDynamicMemoryRepairBureau(station);
}

void FillInformationAboutWork(InformationAboutWork& informationAboutWork, const char* adress, const char* typeOfRepairWork, double cost, double durationOfTheEvent)
{
    if (adress != nullptr && typeOfRepairWork != nullptr)
    {
        DeleteDynamicMemoryInformationAboutWork(informationAboutWork);

        informationAboutWork.addressSize = strlen(adress);
        informationAboutWork.address = new char[informationAboutWork.addressSize + 1];
        strcpy_s(informationAboutWork.address, informationAboutWork.addressSize + 1, adress);

        informationAboutWork.typeOfRepairWorkSize = strlen(typeOfRepairWork);
        informationAboutWork.typeOfRepairWork = new char[informationAboutWork.typeOfRepairWorkSize + 1];
        strcpy_s(informationAboutWork.typeOfRepairWork, informationAboutWork.typeOfRepairWorkSize + 1, typeOfRepairWork);

        informationAboutWork.cost = cost;
        informationAboutWork.durationOfTheEvent = durationOfTheEvent;

    }
    else
    {
        cout << "Error!" << endl;
    }
}

void PrintInformationAboutWork(const InformationAboutWork& informationAboutWork)
{
    cout << "\n____Information about  work____\n";
    cout << endl;
    cout << "Address: " << informationAboutWork.address << endl;
    cout << "Type of repair work: " << informationAboutWork.typeOfRepairWork << endl;
    cout << "Cost: " << informationAboutWork.cost << endl;
    cout << "Duration of the event: " << informationAboutWork.durationOfTheEvent << endl;
}

void DeleteDynamicMemoryInformationAboutWork(InformationAboutWork& informationAboutWork)
{
    if (informationAboutWork.address != nullptr)
    {
        delete[] informationAboutWork.address;
        informationAboutWork.address = nullptr;
        informationAboutWork.addressSize = 0;
    }
    if (informationAboutWork.typeOfRepairWork != nullptr)
    {
        delete[] informationAboutWork.typeOfRepairWork;
        informationAboutWork.typeOfRepairWork = nullptr;
        informationAboutWork.typeOfRepairWorkSize = 0;
    }
}

void AddInformationAboutWorkToBureau(RepairBureau& repairBureau, const InformationAboutWork& informationAboutWork)
{
    if (repairBureau.informationArray == nullptr)
    {
        repairBureau.sizeinformationArray = 4;
        repairBureau.position = 0;
        repairBureau.informationArray = new InformationAboutWork[repairBureau.sizeinformationArray];
    }
    else if (repairBureau.position == repairBureau.sizeinformationArray - 1)
    {
        InformationAboutWork* tempArray = new InformationAboutWork[repairBureau.sizeinformationArray * 2];
        for (size_t i = 0; i < repairBureau.sizeinformationArray; i++)
        {
            tempArray[i] = repairBureau.informationArray[i];
        }
        delete[] repairBureau.informationArray;
        repairBureau.informationArray = tempArray;
        repairBureau.sizeinformationArray *= 2;
    }
    repairBureau.informationArray[repairBureau.position++] = informationAboutWork;
}

void AddInformationAboutWorkToBureau(RepairBureau& repairBureau, const char* adress, const char* typeOfRepairWork, double cost, double durationOfTheEvent)
{
    InformationAboutWork temp;
    FillInformationAboutWork(temp, adress, typeOfRepairWork, cost, durationOfTheEvent);
    AddInformationAboutWorkToBureau(repairBureau, temp);
}

void DeleteDynamicMemoryRepairBureau(RepairBureau& repairBureau) {

    if (repairBureau.informationArray != nullptr)
    {
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            DeleteDynamicMemoryInformationAboutWork(repairBureau.informationArray[i]);
        }
    }
    delete[] repairBureau.informationArray;
    repairBureau.informationArray = nullptr;
    repairBureau.sizeinformationArray = 0;
    repairBureau.position = 0;
}

void PrintBureauInfo(const RepairBureau& repairBureau) {

    if (repairBureau.informationArray != nullptr)
    {
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            PrintInformationAboutWork(repairBureau.informationArray[i]);
        }
    }
}

void ChangeInformationAdress(InformationAboutWork& informationAboutWork, const char* adress)
{
    if (adress != nullptr)
    {
        delete[] informationAboutWork.address;
        informationAboutWork.addressSize = strlen(adress);
        informationAboutWork.address = new char[informationAboutWork.addressSize + 1];
        strcpy_s(informationAboutWork.address, informationAboutWork.addressSize + 1, adress);
    }
    else
    {
        cout << "Error!\n";
    }
}

void ChangeInformationType(InformationAboutWork& informationAboutWork, const char* typeOfRepairWork)
{
    if (typeOfRepairWork != nullptr)
    {
        delete[] informationAboutWork.typeOfRepairWork;
        informationAboutWork.typeOfRepairWorkSize = strlen(typeOfRepairWork);
        informationAboutWork.typeOfRepairWork = new char[informationAboutWork.typeOfRepairWorkSize + 1];
        strcpy_s(informationAboutWork.typeOfRepairWork, informationAboutWork.typeOfRepairWorkSize + 1, typeOfRepairWork);
    }
    else
    {
        cout << "Error!\n";
    }
}

void ChangeInformationCost(InformationAboutWork& informationAboutWork, double cost)
{
    informationAboutWork.cost = cost;
}

void ChangeInformationDuration(InformationAboutWork& informationAboutWork, double durationOfTheEvent)
{
    informationAboutWork.durationOfTheEvent = durationOfTheEvent;
}

void SortByCost(RepairBureau& repairBureau)
{
    if (repairBureau.informationArray != nullptr && repairBureau.position > 1)
    {
        for (size_t i = 0; i < repairBureau.position - 1; i++)
        {
            for (size_t j = 0; j < repairBureau.position - 1 - i; j++)
            {
                if (repairBureau.informationArray[j].cost < repairBureau.informationArray[j + 1].cost)
                {
                    InformationAboutWork temp = repairBureau.informationArray[j];
                    repairBureau.informationArray[j] = repairBureau.informationArray[j + 1];
                    repairBureau.informationArray[j + 1] = temp;
                }
            }
        }
    }
}

void FindLongestWork(RepairBureau& repairBureau)
{
    if (repairBureau.informationArray != nullptr)
    {
        size_t maxCost = 0;
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            if (repairBureau.informationArray[i].durationOfTheEvent > repairBureau.informationArray[maxCost].durationOfTheEvent)
            {
                maxCost = i;
            }
        }
        cout << endl;
        cout << "The longest work: " << endl;
        PrintInformationAboutWork(repairBureau.informationArray[maxCost]);
    }
    else
    {
        cout << "There are no works to display" << endl;
    }
}

void GetWorksBelowCost(RepairBureau& repairBureau, double maxCost)
{
    if (repairBureau.informationArray != nullptr)
    {
        bool check = false;
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            if (repairBureau.informationArray[i].cost < maxCost)
            {
                PrintInformationAboutWork(repairBureau.informationArray[i]);
                check = true;
            }
        }
        if (!check)
        {
            cout << endl;
            cout << "There are no works with cost below " << maxCost << endl;
        }
    }
}

void GetWorksByAdress(RepairBureau& repairBureau, const char* adress)
{
    if (repairBureau.informationArray != nullptr && adress != nullptr)
    {
        bool check = false;
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            if (strcmp(repairBureau.informationArray[i].address, adress) == 0)
            {
                PrintInformationAboutWork(repairBureau.informationArray[i]);
                check = true;
            }
        }
        if (!check)
        {
            cout << endl;
            cout << "There are no works at the specified address" << endl;
        }
    }
}

void GetCostByAdress(RepairBureau& repairBureau, const char* adress)
{
    double totalCost = 0;
    if (repairBureau.informationArray != nullptr && adress != nullptr)
    {
        for (size_t i = 0; i < repairBureau.position; i++)
        {
            if (strcmp(repairBureau.informationArray[i].address, adress) == 0)
            {
                totalCost += repairBureau.informationArray[i].cost;
            }
        }
    }
    cout << endl;
    cout << "Total cost at this adress: " << totalCost << endl;
}

bool DeleteInformationAboutWorkFromBureau(RepairBureau& repairBureau, int index)
{
    if (index >= 0)
    {
        InformationAboutWork* temp = new InformationAboutWork[repairBureau.sizeinformationArray];
        int tempPosition = 0;
        for (size_t i = 0; i < index; i++)
        {
            temp[tempPosition++] = repairBureau.informationArray[i];
        }
        for (size_t i = index + 1; i < repairBureau.position; i++)
        {
            temp[tempPosition++] = repairBureau.informationArray[i];
        }
        DeleteDynamicMemoryInformationAboutWork(repairBureau.informationArray[index]);
        repairBureau.position--;
        repairBureau.informationArray = temp;

        return true;
    }
    return false;
}