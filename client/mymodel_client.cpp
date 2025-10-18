#include <iostream>
#include <string>
#include <curl/curl.h>

// Функция для выполнения HTTP POST запроса
size_t WriteCallback(void *contents, size_t size, size_t nmemb, std::string *output) {
    size_t total_size = size * nmemb;
    output->append((char*)contents, total_size);
    return total_size;
}

std::string postRequest(const std::string& url, const std::string& jsonData) {
    CURL *curl;
    CURLcode res;
    std::string response;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, jsonData.length());

        // Заголовки
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // Обработчик ответа
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        // Выполнение запроса
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;
            response = "ERROR"; // или другая индикация ошибки
        }

        // Очистка
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return response;
}


int main() {
    // Пример использования для /predict
    std::string dockerIP = "127.0.0.1";
    std::string port = "5000";
    std::string baseUrl = "http://" + dockerIP + ":" + port;

    std::string predictUrl = baseUrl + "/predict";
    std::string predictJson = R"({"data": "some_input_data"})"; // Raw string literal

    std::string predictResponse = postRequest(predictUrl, predictJson);

    std::cout << "/predict response: " << predictResponse << std::endl;

    // Пример использования для /load_data
//    std::string loadDataUrl = "http://localhost:5000/load_data"; // Замени на адрес твоего сервера
//    std::string loadDataJson = R"({"file": "path/to/your/data.csv"})"; // Raw string literal
//    std::string loadDataResponse = postRequest(loadDataUrl, loadDataJson);

//  std::cout << "/load_data response: " << loadDataResponse << std::endl;

    return 0;
}
