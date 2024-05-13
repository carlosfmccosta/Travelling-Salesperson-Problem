//
// Created by goncalo on 13-05-2024.
//

#ifndef DA2324_PRJ2_G106_LOGSTREAM_H
#define DA2324_PRJ2_G106_LOGSTREAM_H

#include <iostream>
#include <fstream>

class LogStream {
public:
    /**
     * @brief Constructor for initializing the log stream.
     */
    LogStream() {
        fileStream.open("../output.log", std::ofstream::app);  // Append mode
    }

    /**
     * @brief Overloaded insertion operator for logging.
     *
     * @tparam T The type of the value to be logged.
     * @param mValue The value to be logged.
     * @return LogStream& Reference to the LogStream object for chaining.
     */
    template<typename T>
    LogStream& operator<<(const T& mValue) {
        fileStream << mValue;    // Output to file
        std::cout << mValue;     // Output to terminal
        return *this;
    }

private:
    std::ofstream fileStream;  ///< Stream for writing to the log file
};

#endif //DA2324_PRJ2_G106_LOGSTREAM_H
