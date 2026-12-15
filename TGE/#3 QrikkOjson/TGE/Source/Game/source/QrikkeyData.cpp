 //#include "QrikkeyData.h"

 //std::ifstream QrikkeyData::GetFileToReadFrom(const std::string& aFilename)
 //{
 //    std::ifstream fileToReadFrom(aFilename, std::ifstream::in);

 //    jsonf j;
 //    return fileToReadFrom;
 //}

 // jsonf QrikkeyData::GetFile(const std::string& aFilename)
 // {
 //     
 // }

 //const jsonf& QrikkeyData::GetData()
 //{
 //    if (myDataJsonPtr == nullptr)
 //    {
 //        myDataJsonPtr = new jsonf;
 //        GetFileToReadFrom(Files::data) >> *myDataJsonPtr;
 //    }
 //    return *myDataJsonPtr;
 //}

 //const jsonf& QrikkeyData::GetData(std::vector<std::string> aPath)
 //{
 //    jsonf j = GetData();
 //    for (auto s : aPath)
 //    {
 //        j = j.at(s);
 //    }
 //    return j;
 //}

 //jsonf QrikkeyData::GetSaveData(const int aVal)
 //{
 //    GetFileToReadFrom(Files::Array[aVal]) >> myJ;
 //    return myJ;
 //}
