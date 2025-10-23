#include "crow.h"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <opencv2/opencv.hpp>
#include <vector>

int main() {
    crow::SimpleApp app;

    // Define routes
    CROW_ROUTE(app, "/")([](){
        return "Hello, World from Crow!";
    });

    CROW_ROUTE(app, "/api/health")([](){
        return crow::response(200, "OK");
    });

    CROW_ROUTE(app, "/api/greet/<string>")([](const std::string& name){
        return crow::response(200, "Hello, " + name + "!");
    });

    CROW_ROUTE(app, "/api/data").methods("GET"_method, "POST"_method)([](const crow::request& req){
        if (req.method == "GET"_method) {
            crow::json::wvalue response;
            response["message"] = "This is a GET request";
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%d %H:%M:%S UTC");
            response["timestamp"] = ss.str();
            return crow::response(200, response);
        } else if (req.method == "POST"_method) {
            auto json_body = crow::json::load(req.body);
            if (!json_body) {
                return crow::response(400, "Invalid JSON");
            }
            
            crow::json::wvalue response;
            response["message"] = "Data received";
            response["received_data"] = json_body;
            return crow::response(201, response);
        }
        return crow::response(405, "Method not allowed");
    });

    // Image rendering endpoint
    CROW_ROUTE(app, "/render").methods("POST"_method)([](const crow::request& req){
        auto json_body = crow::json::load(req.body);
        if (!json_body) {
            return crow::response(400, "Invalid JSON");
        }

        try {
            // Parse JSON parameters for image generation
            int width = json_body.has("width") ? json_body["width"].i() : 400;
            int height = json_body.has("height") ? json_body["height"].i() : 300;
            std::string text = json_body.has("text") ? std::string(json_body["text"].s()) : std::string("Hello World!");
            int font_size = json_body.has("font_size") ? json_body["font_size"].i() : 2;
            
            // Create image using OpenCV
            cv::Mat image = cv::Mat::zeros(height, width, CV_8UC3);
            
            // Set background color (you can make this configurable via JSON)
            if (json_body.has("bg_color") && json_body["bg_color"].size() == 3) {
                cv::Scalar bg_color(
                    json_body["bg_color"][2].i(), // BGR format
                    json_body["bg_color"][1].i(),
                    json_body["bg_color"][0].i()
                );
                image.setTo(bg_color);
            } else {
                image.setTo(cv::Scalar(50, 50, 50)); // Default dark gray
            }
            
            // Add text to image
            cv::Scalar text_color(255, 255, 255); // White text
            if (json_body.has("text_color") && json_body["text_color"].size() == 3) {
                text_color = cv::Scalar(
                    json_body["text_color"][2].i(), // BGR format
                    json_body["text_color"][1].i(),
                    json_body["text_color"][0].i()
                );
            }
            
            // Calculate text position to center it
            int baseline = 0;
            cv::Size text_size = cv::getTextSize(text, cv::FONT_HERSHEY_SIMPLEX, font_size, 2, &baseline);
            cv::Point text_origin((width - text_size.width) / 2, (height + text_size.height) / 2);
            
            cv::putText(image, text, text_origin, cv::FONT_HERSHEY_SIMPLEX, font_size, text_color, 2);
            
            // Encode image to PNG
            std::vector<uchar> buffer;
            std::vector<int> compression_params = {cv::IMWRITE_PNG_COMPRESSION, 9};
            bool success = cv::imencode(".png", image, buffer, compression_params);
            
            if (!success) {
                return crow::response(500, "Failed to encode image");
            }
            
            // Create response with PNG data
            crow::response res(200);
            res.set_header("Content-Type", "image/png");
            res.set_header("Content-Length", std::to_string(buffer.size()));
            res.body = std::string(buffer.begin(), buffer.end());
            
            return res;
            
        } catch (const std::exception& e) {
            return crow::response(500, std::string("Error generating image: ") + e.what());
        }
    });

    // Configure and start server
    app.port(8080).multithreaded().run();

    return 0;
}