#pragma once
#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include "util.hpp"
#include <mutex>
#include <boost/algorithm/string.hpp>
namespace ns_index
{
  struct DocInfo
  {
    std::string title;
    std::string content; // 去标签后的内容
    std::string url;
    uint64_t id;
  };

  struct InvertedElem
  {
    uint64_t doc_id;
    std::string word;
    int weight;
    InvertedElem() : weight(0) {};
  };

  typedef std::vector<InvertedElem> InvertedList;

  class Index
  {
  private:
    Index()
    {
    }

    Index(const Index &) = delete;
    Index &operator=(const Index &) = delete;

  public:
    ~Index()
    {
    }
    static Index *instance;
    static std::mutex mtx;

  public:
    static Index *GetInstance()
    {
      if (instance == nullptr)
      {
        mtx.lock();
        if (instance == nullptr)
        {
          instance = new Index();
        }
        mtx.unlock();
      }
      return instance;
    }
    // 根据id找文档

    DocInfo *GetForwordIndex(uint64_t id)
    {
      if (id >= forward_index.size())
      {
        std::cerr << "id is outrange" << std::endl;
        return nullptr;
      }
      return &forward_index[id];
    }
    // 根据文档找一串id
    InvertedList *GetInvertedIndex(const std::string &word)
    {
      auto it = inverted_index.find(word);
      if (it == inverted_index.end())
      {
        std::cerr << "word " << "have no invertedList" << std::endl;
        return nullptr;
      }
      return &(it->second);
    }

    // 根据去标签后的内容，构建正排倒排
    bool BuildIndex(const std::string &input) // 把parser处理完的数据给我
    {
      std::ifstream in(input, std::ios::in | std::ios::binary);
      if (!in.is_open())
      {
        std::cerr << input << " open error" << std::endl;
        return false;
      }
      std::string line;
      int count = 0;
      while (getline(in, line))
      {
        DocInfo *doc = BuildForwardIndex(line);
        if (doc == nullptr)
        {
          std::cerr << line << "BuildForwardIndex error" << std::endl;
          continue;
        }
        BuildInvertedIndex(*doc);
        count++;
        if(count%50==0)
        {
          std::cout<<"已建立的索引文档: "<<count<<std::endl;
        }
      }
      return true;
    }

  private:
    DocInfo *BuildForwardIndex(const std::string &line)
    {

      // 解析line
      // line->分成3份,存入results
      std::vector<std::string> results;

      // 分割
      const std::string SEP = "\3"; // 行内分割符
      ns_util::StringUtil::split(line, &results, SEP);
      if (results.size() != 3)
      {
        return nullptr;
      }

      // 存入forward_index
      DocInfo doc;
      doc.title = results[0];
      doc.content = results[1];
      doc.url = results[2];
      doc.id = forward_index.size();

      forward_index.push_back(std::move(doc));
      return &forward_index.back();
    }

    bool BuildInvertedIndex(const DocInfo doc)
    {
      struct word_cnt
      {
        int title_cnt;
        int content_cnt;

        word_cnt() : title_cnt(0), content_cnt(0) {}
      };

      std::unordered_map<std::string, word_cnt> word_map; // 暂存词频的映射表，，吃葡萄不吐葡萄皮，每个关键词对应权重
      //对标题切分
      std::vector<std::string> title_words;
      ns_util::JiebaUtil::CutString(doc.title, &title_words); // 切分


      // if(doc.id==77)
      // {
      //   for(auto s:title_words)
      //   {
      //     std::cout<<"title: "<<s<<std::endl;
      //   }

      // }
      for (std::string s : title_words)
      {
        boost::to_lower(s);      // 不区分大小写
        word_map[s].title_cnt++; // 吃/葡萄/不吐/葡萄/皮/，每个都有权重
      }

      //对文本切分
      std::vector<std::string> content_words;
      ns_util::JiebaUtil::CutString(doc.content, &content_words);
      // if(doc.id==77)
      // {
      //   for(auto s:content_words)
      //   {
      //     std::cout<<"content: "<<s<<std::endl;
      //   }
      // }

      for (std::string s : content_words)
      {
        boost::to_lower(s); // 处理文本
        word_map[s].content_cnt++;
      }

#define X 10
#define Y 1
      // hello,HELLO不分大小写，都改为小写
      for (auto &pair : word_map)
      {
        InvertedElem item;
        item.doc_id = doc.id;
        item.word = pair.first;
        item.weight = X * pair.second.title_cnt + Y * pair.second.content_cnt;

        InvertedList &invertedlist = inverted_index[pair.first]; // 没有会自动创建， 有就自动追加，第一篇文章葡萄权重10，第二篇文章葡萄权重16
        invertedlist.push_back(item);                            // 葡萄追加
      }
      return true;
    }

  private:
    // 正排索引，数组下标是id
    std::vector<DocInfo> forward_index;
    // 倒排索引，一个关键字对应一个链表
    std::unordered_map<std::string, InvertedList> inverted_index;
  };

  Index *Index::instance = nullptr;
  std::mutex Index::mtx;
};
