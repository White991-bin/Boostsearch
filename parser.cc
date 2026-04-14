#include <iostream>
#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "util.hpp"

//存放html文件
const std::string src_path="data/input";
const std::string output="data/raw_html/raw.txt";

typedef struct DocInfo{
    std::string title;  //文章标题
    std::string content;//文章内容
    std::string url; //文章在官网url

}DocInfo_t;
//const & 输入
//* 输出
//& 输入输出

bool Enumfile(const std::string &src_path,std::vector<std::string> *files_list);
bool ParseHtml(const std::vector<std::string> &files_list,std::vector<DocInfo_t> *results);
bool SaveHtml(const std::vector<DocInfo_t> &results,const std::string& output);

int main()
{
  std::vector<std::string> files_list; //递归式把html文件名带路径放入files_list,方便一个个读取文件

  if(!Enumfile(src_path,&files_list))
  {
    std::cerr<<"enum file_name error"<<std::endl;
    return 1;
  }
  
  std::vector<DocInfo_t> results; 
  if(!ParseHtml(files_list,&results)) //把文件内容分割
  {
    std::cerr<<"parse html error"<<std::endl;
    return 2;
  }

  if(!SaveHtml(results,output)) //文件内容写入
  {
    std::cerr<<"save html error"<<std::endl;
    return 3;
  }
  return 0;
}

bool Enumfile(const std::string &src_path,std::vector<std::string> *files_list)
{
    namespace fs=boost::filesystem;
    fs::path root_path(src_path);

    if(!fs::exists(root_path))
    {
      std::cerr<<src_path<<"not exists"<<std::endl;
      return false;
    }

    //定义空迭代器，判断递归结束
    fs::recursive_directory_iterator end;
    for(fs::recursive_directory_iterator it(root_path);it!=end;it++)
    {
      if(!fs::is_regular_file(*it))
      {
        continue;
      }
      if(it->path().extension()!=".html")
      {
        continue;
      }
      //std::cout<<"Debug:"<<it->path().string()<<std::endl;
      files_list->push_back(it->path().string());
    }
    return true;
}
static bool ParseTitle(const std::string& file,std::string* title)
{
  std::size_t begin=file.find("<title>");
  if(begin==std::string::npos)
  {
    return false;
  }
  std::size_t end=file.find("</title>");
  if(end==std::string::npos)
  {
    return false;
  }
  begin += std::string("<title>").size();
  if(end<begin)
  {
    return false;
  }
  *title=file.substr(begin,end-begin);
  return true;
}

static bool ParseContent(const std::string &file,std::string* content)
{
   //去标签，简易的状态机
  enum status{
      LABLE,
      CONTENT  
  };
  enum status s=LABLE;
  for(char c:file)
  {
    switch(s)
    {
        case LABLE:
          {
            if(c=='>')s=CONTENT;
            break;
          }
        case CONTENT:
          {
            if(c=='<')s=LABLE;
            else{
              //不想保留\n,把它作为HTML分隔符
              if(c=='\n')c=' ';
              *content+=c;
            }
            break;
          }
        default:
          break;
    }
  }
  return true;
}

static bool ParseUrl(const std::string& file_path,std::string *url)
{
  std::string url_head="https://www.boost.org/doc/libs/1_78_0/doc/html";
	std::string url_tail=file_path.substr(src_path.size());
	*url=url_head+url_tail;
  return true;
}
// static void ShowDoc(const DocInfo_t &doc){
//   std::cout<<"title:"<<doc.title<<std::endl;
//   std::cout<<"content:"<<doc.content<<std::endl;
//   std::cout<<"url:"<<doc.url<<std::endl;
// }

bool ParseHtml(const std::vector<std::string>& file_list,std::vector<DocInfo_t> *results)
{
    for(const std::string &file :file_list)
    {
      //1.读取文件，Read()
      std::string result;
      if(!ns_util::FileUtil::ReadFile(file,&result))
      {
        continue;
      }

      DocInfo_t doc;
      //2.解析文件，提取标题
      if(!ParseTitle(result,&doc.title))
      {
        continue;
      }
      //3.解析文件，提取文本，也就是去标签化
      if(!ParseContent(result,&doc.content))
      {
        continue;
      }
      //4.解析文件，构建url
      if(!ParseUrl(file,&doc.url))
      {
        continue;
      }

      //done,当前文件完成解析，加入
    
    results->push_back(std::move(doc));
    //ShowDoc(doc);
  
    }

  
    return true;

}

bool SaveHtml(const std::vector<DocInfo_t>& results,const std::string &output)
{
#define SEP '\3'

  std::ofstream out(output,std::ios::out | std::ios::binary| std::ios::trunc);
  if(!out.is_open())
  {
    std::cerr<<output<<":  open error"<<std::endl;
    perror("无法打开的原因");
    return false;
  }
  for(auto it:results)
  {
    std::string out_string="";
    out_string+=it.title;
    out_string+=SEP;
    out_string+=it.content;
    out_string+=SEP;
    out_string+=it.url;
    out_string+='\n';

    out.write(out_string.c_str(),out_string.size());
  }
  out.close();
  return true;
}

