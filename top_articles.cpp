#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;


struct Article {
    string name;
    int comments;
};


size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}


string fetchPage(int page) {
    CURL* curl = curl_easy_init();
    string response;
    
    if (curl) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return response;
}

vector<string> topArticles(int limit) {
    vector<Article> all_articles;
    int current_page = 1;
    int total_pages = 1;

    // data fetching loop
    do {
        string raw_data = fetchPage(current_page);
        if (raw_data.empty()) break;

        auto res = json::parse(raw_data);
        total_pages = res["total_pages"];

        for (auto& item : res["data"]) {
            string name = "";
            
            // Name Fallback Logic
            if (!item["title"].is_null()) {
                name = item["title"];
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"];
            }

        
            if (name.empty()) continue;

            int comment_count = item["num_comments"].is_null() ? 0 : (int)item["num_comments"];
            all_articles.push_back({name, comment_count});
        }
        
        current_page++;
    } while (current_page <= total_pages);

  
    sort(all_articles.begin(), all_articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments) {
            return a.comments > b.comments; 
        }
        return a.name > b.name; 
    });


    vector<string> result;
    for (int i = 0; i < limit && i < all_articles.size(); ++i) {
        result.push_back(all_articles[i].name);
    }

    return result;
}

int main() {
 
    curl_global_init(CURL_GLOBAL_DEFAULT);

    int limit = 5;
    cout << "Fetching top " << limit << " articles based on comment count....." << endl;
    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;

    try {
       
        vector<string> result = topArticles(limit);

       
        if (result.empty()) {
            cout << "No articles found or failed to fetch data." << endl;
        } else {
            for (int i = 0; i < result.size(); ++i) {
                cout << i + 1 << ". " << result[i] << endl;
            }
        }
    } catch (const exception& e) {
        cerr << "An error occurred: " << e.what() << endl;
    }

   
    curl_global_cleanup();

    return 0;
}