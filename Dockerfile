FROM gcc:latest
WORKDIR /usr/src/cache-server
COPY main.cpp .
RUN g++ -std=c++17 main.cpp -o cache_server
EXPOSE 5000
CMD ["./cache_server"]