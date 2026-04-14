#pragma once
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <stdarg.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;
#define SIZE 1024

#define Info 0
#define Debug 1
#define Warning 2
#define Error 3
#define Fatal 4

#define Screen    1
#define Onefile   2
#define Classfile 3

#define Logfile "log.txt"
class Log{
public:
    Log()
    {
        printmethod=Screen;
        path="./log/";
        mkdir(path.c_str(), 0777);
    }
    void Enable(int method)
    {
        printmethod=method;
    }
    string levelToString(int level)
    {
         switch(level)
        {
            case Info:
            return "Info";
            case Debug:
            return "Debug";
            case Warning:
            return "Warning";
            case Error:
            return "Error";
            case Fatal:
            return "Fatal";
       }
    }
/*
void logmassage(int level,char* format, ...)
{
    time_t t=time(nullptr);
    struct tm *ctime = localtime(&t);
    char leftbuffer[SIZE];
    snprintf(leftbuffer,sizeof(leftbuffer),"[%s][%d-%d-%d %d %d %d]",levelToString(level).c_str(),ctime->tm_year+1900,ctime->tm_mon+1,ctime->tm_mday,ctime->tm_min,ctime->tm_sec);

    va_list(s);
    va_start(s,format);

    char rightbuffer[SIZE];
    vsnprintf(rightbuffer,sizeof(rightbuffer),format,s);
    va_end(s);

    char logtxt[SIZE*2];
    snprintf(logtxt,sizeof(logtxt),"%s %s\n",leftbuffer,rightbuffer);

    printf("%s\n",logtxt);

}*/
    void operator()(int level,const char* format, ...)
    {
    time_t t=time(nullptr);
    struct tm *ctime = localtime(&t);
    char leftbuffer[SIZE];
    snprintf(leftbuffer,sizeof(leftbuffer),"[%s][%d-%d-%d %d %d %d]",levelToString(level).c_str(),ctime->tm_year+1900,ctime->tm_mon+1,ctime->tm_mday,ctime->tm_hour,ctime->tm_min,ctime->tm_sec);

    va_list(s);
    va_start(s,format);

    char rightbuffer[SIZE];
    vsnprintf(rightbuffer,sizeof(rightbuffer),format,s);
    va_end(s);

    char logtxt[SIZE*2];
    snprintf(logtxt,sizeof(logtxt),"%s %s",leftbuffer,rightbuffer);

    //printf("%s\n",logtxt);
    printlog(level,logtxt);
    }
    void printlog(int level,const string& logtxt)
    {
        switch(printmethod)
        {
            case Screen:
            cout<<logtxt<<endl;
            break;
            case Onefile:
            printOnefile(Logfile,logtxt);
            break;
            case Classfile:
            printClassfile(level,logtxt);
            break;
        }
    }
    void printOnefile(const string& failname,const string& logtxt)
    {
        string _failname = path + failname;
        int fd=open(_failname.c_str(),O_WRONLY|O_CREAT|O_APPEND,0666);
        if(fd<0)
        {
            return;
        }
        write(fd,logtxt.c_str(),logtxt.size());
        close(fd);
    }
    void printClassfile(int level,const string& logtxt)
    {
        string _failname=Logfile;
        _failname += ".";
        _failname += levelToString(level);
        printOnefile(_failname,logtxt); 
    }
    ~Log()
    {}
private:
    int printmethod;
    string path;

};