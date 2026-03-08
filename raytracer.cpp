#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <thread>
#include <atomic>
#include "parser.h"
#include "ppm.h"
#include "scene.h"
#include "shading.h"
#include "camera.h"

class Raytracer {
private:
    Scene scene;
    int numThreads;

public:
    explicit Raytracer(const std::string& sceneFile, int threads = 8) 
        : scene(sceneFile), numThreads(threads) {
        std::cout << "\n=== Scene Loaded ===\n";
        std::cout << "Background: (" << scene.getBackgroundColor().x << ", "
                  << scene.getBackgroundColor().y << ", " << scene.getBackgroundColor().z << ")\n";
        std::cout << "Ambient: (" << scene.getAmbientLight().x << ", "
                  << scene.getAmbientLight().y << ", " << scene.getAmbientLight().z << ")\n";
        std::cout << "Point lights: " << scene.getPointLights().size() << "\n";
        std::cout << "Cameras: " << scene.getCameras().size() << "\n";
        std::cout << "Threads: " << numThreads << "\n";
        std::cout << "====================\n\n";
    }

    void render() {
        const auto& cams = scene.getCameras();
        std::cout << "Starting render with " << cams.size() << " camera(s)...\n";
        for (size_t camIdx = 0; camIdx < cams.size(); ++camIdx) {
            renderCamera(cams[camIdx], camIdx);
        }
        std::cout << "Rendering complete!\n";
    }

private:
    void renderRows(const Camera& camera, unsigned char* image, 
                   int width, int height, int startRow, int endRow,
                   std::atomic<int>& rowsCompleted) {
        for (int j = startRow; j < endRow; ++j) {
            for (int i = 0; i < width; ++i) {
                Ray ray = camera.generateRay(i, j);
                Vec3 color = Shader::traceRay(ray, scene, 0);
                
                size_t pixelIndex = (static_cast<size_t>(j) * width + i) * 3;
                Shader::toRGB(color, &image[pixelIndex]);
            }
            
            rowsCompleted.fetch_add(1, std::memory_order_relaxed);
        }
    }

    void renderCamera(const Camera& camera, size_t cameraIndex) {
        const int width  = camera.getWidth();
        const int height = camera.getHeight();
        const std::string imageName = camera.imageName;

        std::cout << "\nRendering camera " << (cameraIndex + 1) << ": " << imageName << "\n";
        std::cout << "Resolution: " << width << "x" << height << "\n";

        std::vector<unsigned char> image(static_cast<size_t>(width) * height * 3);

        const auto startTime = std::chrono::high_resolution_clock::now();

        std::atomic<int> rowsCompleted(0);

        std::vector<std::thread> threads;
        threads.reserve(numThreads);

        int rowsPerThread = height / numThreads;
        int remainderRows = height % numThreads;

        int currentRow = 0;
        for (int t = 0; t < numThreads; ++t) {
            int rowsForThisThread = rowsPerThread + (t < remainderRows ? 1 : 0);
            int startRow = currentRow;
            int endRow = currentRow + rowsForThisThread;
            
            threads.emplace_back([this, &camera, &image, width, height, startRow, endRow, &rowsCompleted]() {
                this->renderRows(camera, image.data(), width, height, startRow, endRow, rowsCompleted);
            });
            
            currentRow += rowsForThisThread;
        }

        const int totalRows = height;
        int lastProgress = 0;
        while (rowsCompleted.load(std::memory_order_relaxed) < totalRows) {
            int currentProgress = (rowsCompleted.load(std::memory_order_relaxed) * 100) / totalRows;
            if (currentProgress != lastProgress) {
                std::cout << "\rProgress: " << currentProgress << "%" << std::flush;
                lastProgress = currentProgress;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        for (auto& thread : threads) {
            thread.join();
        }

        const auto endTime = std::chrono::high_resolution_clock::now();
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();

        std::cout << "\rProgress: 100%\n";
        std::cout << "Render time: " << (ms / 1000.0) << " seconds\n";
        std::cout << "Writing output to " << imageName << "...\n";

        write_ppm(imageName.c_str(), image.data(), width, height);

        std::cout << "Camera " << (cameraIndex + 1) << " complete!\n";
    }
};

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            std::cerr << "Usage: " << argv[0] << " <scene.xml> [num_threads]\n";
            return 1;
        }

        const std::string sceneFile = argv[1];
        
        int numThreads = std::thread::hardware_concurrency();
        if (numThreads == 0) numThreads = 8;

        if (argc >= 3) {
            numThreads = std::atoi(argv[2]);
            if (numThreads <= 0) {
                std::cerr << "Invalid number of threads. Using hardware default.\n";
                numThreads = std::thread::hardware_concurrency();
                if (numThreads == 0) numThreads = 8;
            }
        }

        std::cout << "Loading scene: " << sceneFile << "\n";

        Raytracer raytracer(sceneFile, numThreads);
        raytracer.render();

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "\nError: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "\nUnknown error occurred!\n";
        return 1;
    }
}
