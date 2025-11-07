#include <ctti/nameof.hpp>
#include <ctti/type_id.hpp>
#include <ctti/serialization.hpp>
#include <ctti/symbol.hpp>
#include <ctti/map.hpp>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <tuple>
#include <chrono>
#include <thread>
#include <random>

// 定义一个简单的网络数据包结构
struct NetworkPacket
{
    int id;
    std::string data;
    std::vector<int*> numbers;
    std::unordered_map<std::string*, int*> map_data;
    std::tuple<int*, std::string*> tuple_data;
    
    using ctti_model = ctti::model<id, data, numbers, map_data, tuple_data>;
};

// 使用CTTI定义符号
CTTI_DEFINE_SYMBOL(id)
CTTI_DEFINE_SYMBOL(data)
CTTI_DEFINE_SYMBOL(numbers)
CTTI_DEFINE_SYMBOL(map_data)
CTTI_DEFINE_SYMBOL(tuple_data)

// 为NetworkPacket定义模型
namespace ctti
{
    ctti::model<id, data, numbers, map_data, tuple_data> ctti_model(ctti::type_tag<NetworkPacket>);
}

// 模拟网络发送函数，可能会超时
bool simulate_network_send(const std::string& data, int timeout_ms)
{
    // 模拟随机超时
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1000);
    int delay = dis(gen);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    
    // 如果延迟超过超时时间，返回失败
    return delay < timeout_ms;
}

// 模拟网络接收函数
std::string simulate_network_receive()
{
    // 模拟接收数据
    return R"({"id": 1, "data": "test", "numbers": [1, 2, 3], "map_data": [["key", 42]], "tuple_data": [5, "value"]})";
}

int main()
{
    // 测试1：序列化模块空指针安全处理
    std::cout << "=== 测试1：序列化模块空指针安全处理 ===" << std::endl;
    
    NetworkPacket packet;
    packet.id = 1;
    packet.data = "test data";
    
    // 添加一些空指针
    packet.numbers.push_back(new int(1));
    packet.numbers.push_back(nullptr); // 空指针
    packet.numbers.push_back(new int(3));
    
    // 序列化到JSON
    std::stringstream ss;
    ctti::serialization::serialize(ctti::serialization::json_formatter(), ss, packet);
    
    std::cout << "序列化结果：" << ss.str() << std::endl;
    
    // 测试2：网络超时与重连机制
    std::cout << "\n=== 测试2：网络超时与重连机制 ===" << std::endl;
    
    const int timeout_ms = 500;
    const int max_retries = 3;
    int retry_count = 0;
    bool send_success = false;
    
    while (retry_count < max_retries && !send_success)
    {
        auto start_time = std::chrono::steady_clock::now();
        
        // 尝试发送数据
        send_success = simulate_network_send(ss.str(), timeout_ms);
        
        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
        
        if (send_success)
        {
            std::cout << "第" << retry_count + 1 << "次尝试发送成功，耗时：" << duration << "ms" << std::endl;
        }
        else
        {
            std::cout << "第" << retry_count + 1 << "次尝试发送超时，耗时：" << duration << "ms" << std::endl;
            retry_count++;
            
            // 模拟重连延迟
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    }
    
    if (send_success)
    {
        // 模拟接收数据
        std::string received_data = simulate_network_receive();
        std::cout << "接收数据：" << received_data << std::endl;
        
        // 反序列化
        NetworkPacket received_packet;
        nlohmann::json json_obj = nlohmann::json::parse(received_data);
        ctti::serialization::json_reader reader(json_obj);
        ctti::serialization::deserialize(reader, received_packet);
        
        std::cout << "反序列化结果：id=" << received_packet.id << ", data=" << received_packet.data << std::endl;
    }
    else
    {
        std::cout << "多次尝试发送失败，放弃" << std::endl;
    }
    
    // 清理资源
    for (int* num : packet.numbers)
    {
        if (num != nullptr)
        {
            delete num;
        }
    }
    
    std::cout << "\n所有测试完成，按回车键退出..." << std::endl;
    std::cin.get();
    
    return 0;
}
