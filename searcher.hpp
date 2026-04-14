#pragma once

#include "index.hpp"
#include "util.hpp"
#include <unordered_map>
#include "jsoncpp/json/json.h"
namespace ns_searcher{
  struct InvertedElemPrint
  {
    uint64_t doc_id;
    int weight;
    std::vector<std::string> words;
    InvertedElemPrint():doc_id(0),weight(0){}
  };
  class Searcher{
    private:  
      ns_index::Index *index; //供系统查找的索引
    
    public:
      Searcher(){}
      ~Searcher(){}

    void InitSearcher(const std::string& input)
    {
        //1.获取或创建Index对象
        index = ns_index::Index::GetInstance(); 
        std::cout<<"单例对象成功 success"<<std::endl;
        //2.根据Index对象建立索引
        index->BuildIndex(input);
        std::cout<<"建立正排倒排索引成功 success"<<std::endl;
    }
    
    //query 搜素关键字
    //json_string 返回给用户结果
    void Search(const std::string& query,std::string *json_string)
    {
      //1.[分词]，把query按照searcher要求分词
      std::vector<std::string> words;
      ns_util::JiebaUtil::CutString(query,&words);


      
      //2.[触发]，根据分词各个词，进行index查找，建立index忽略大小写，这里搜索也要忽略
      //ns_index::InvertedList inverted_list_all;
      std::vector<InvertedElemPrint> inverted_list_all;
      std::unordered_map<uint64_t,InvertedElemPrint> tokens_map;

      for(std::string word:words)
      {
          boost::to_lower(word);
          ns_index::InvertedList *inverted_list=  index->GetInvertedIndex(word);
          if(inverted_list==nullptr)
          {
            continue;
          }
          //不够完美，多个词对应同一篇文章，可能http重复
          //inverted_list_all.insert(inverted_list_all.end(),inverted_list->begin(),inverted_list->end());
          //去重
          for(const auto &elem: *inverted_list)
          {
            auto &item=tokens_map[elem.doc_id]; 
            //item一定是doc_id相同节点
            item.doc_id=elem.doc_id;
            item.weight+=elem.weight;
            item.words.push_back(elem.word);
          }
          for(auto item:tokens_map)
          {
            inverted_list_all.push_back(std::move(item.second));

          }
      }
      
      //3[合并排序]，吃/葡萄/不吐/葡萄/皮葡萄皮，按权重排序
      
      // sort(inverted_list_all.begin(),inverted_list_all.end(),[](const ns_index::InvertedElem& e1,
      //       const ns_index::InvertedElem& e2){return e1.weight>e2.weight;});
      
      sort(inverted_list_all.begin(),inverted_list_all.end(),
      [](const InvertedElemPrint& e1,const InvertedElemPrint& e2){return e1.weight>e2.weight;});

      //4[构建],根据查找结果，构建Json串，根据Jsoncpp完成序列化&&反序列化
      Json::Value root;
      for(auto& item: inverted_list_all)
      {
        ns_index::DocInfo* doc=index->GetForwordIndex(item.doc_id);
        if(nullptr==doc)
        {
            continue;
        }

        Json::Value elem;
        elem["title"]=doc->title;
        elem["desc"]=GetDesc(doc->content,item.words[0]);   //显示全部结果，但我们只想显示一部分
        elem["url"]=doc->url;
        elem["id"]=(int)item.doc_id;
        elem["weight"]=item.weight;
        
        root.append(elem);
        
      }
      Json::StyledWriter writer;
        //Json::FastWriter writer;
        *json_string=writer.write(root);  //序列化
    }
    std::string GetDesc(const std::string& html_content,const std::string& word)
    {
      //找到word在content中第一次出现位置，往前找50字节，往后找100字节，截取这部分
      const int prev_step=50;
      const int next_step=100;

      auto iter = std::search(html_content.begin(),html_content.end(),word.begin(),word.end(),[](int x,int y){return std::tolower(x)==std::tolower(y);});
      if(iter==html_content.end())
      {
        return "None1";
      }
      int pos=std::distance(html_content.begin(),iter);
      
      //确定位置
      int start=0;
      int end=html_content.size()-1;
      if(pos>start+prev_step)  start=pos-prev_step;
      if(pos+next_step<end) end=pos+next_step;

      //截取返回
      if(start>=end)
      return "None2";
      std::string desc=html_content.substr(start,end-start);
      desc+="...";
      return desc;
    }


  };
};
