#include "cpp-httplib"
#include "searcher.hpp"
#include "log.hpp"
const std::string input ="data/raw_html/raw.txt";
const std::string root_path="./wwwroot";
// int main()
// {
//     httplib::Server svr;
//     //svr.set_base_dir(root_path.c_str());
//     svr.Get("/hi",[](const httplib::Request& req,httplib::Response& rsp){
//         rsp.set_content("你好 世界！","text/plain;charset=utf-8");
//     });
//     std::cout << "正在启动服务器 0.0.0.0:8080...\n";

//     if (!svr.listen("0.0.0.0", 8080)) {
//         std::cout << "启动失败！端口被占用或权限不足\n";
//         system("pause");
//         return 1;
//     }
//     return 0;
// }
Log lg;
int main()
{
    ns_searcher::Searcher search;
    search.InitSearcher(input);

    httplib::Server svr;
    svr.set_base_dir(root_path.c_str());
    svr.Get("/s", [&search](const httplib::Request &req, httplib::Response &rsp){
            if(!req.has_param("word")){
                rsp.set_content("必须要有搜索关键字!", "text/plain; charset=utf-8");
                return;
            }
            std::string word = req.get_param_value("word");
            std::cout << "用户在搜索：" << word << std::endl;
            lg(Info, "用户搜索的: %s",word.c_str());
            std::string json_string;
            search.Search(word, &json_string);
            rsp.set_content(json_string, "application/json");
            //rsp.set_content("你好,世界!", "text/plain; charset=utf-8");
            });

    lg(Info, "服务器启动成功...");
    svr.listen("0.0.0.0", 8080);
    return 0;
}
