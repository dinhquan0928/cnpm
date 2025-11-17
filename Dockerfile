# Image có sẵn g++ để build C++
FROM gcc:latest

# Tạo directory làm việc
WORKDIR /app

# Copy toàn bộ source code vào container
COPY . /app

# Build chương trình
RUN g++ -std=c++17 main.cpp HotelSystem.cpp -o HotelSystem

# Chạy chương trình khi container khởi động
CMD ["./HotelSystem"]

