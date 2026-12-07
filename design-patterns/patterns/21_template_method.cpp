/*!
 * \file 21_template_method.cpp
 * \brief 模板方法模式：数据导出（父类固定「打开-写入-关闭」骨架，子类只填具体步骤）
 */

#include "demos.h"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace
{

class DataExporter
{
public:
    virtual ~DataExporter() = default;

    // 模板方法：流程固定，不可被子类改写（非虚）
    void exportData(const std::vector<std::pair<std::string, int>> &rows)
    {
        openTarget();
        writeHeader();
        for (const auto &row : rows)
        {
            writeRow(row);
        }
        writeFooter();
        closeTarget();
        std::cout << "    导出完成，共 " << rows.size() << " 行\n";
    }

protected:
    // 基本步骤：子类必须实现
    virtual void openTarget() = 0;
    virtual void writeRow(const std::pair<std::string, int> &row) = 0;
    virtual void closeTarget() = 0;

    // 钩子：子类可选择覆盖
    virtual void writeHeader() { std::cout << "    （该格式没有表头）\n"; }
    virtual void writeFooter() {}
};

class CsvExporter : public DataExporter
{
protected:
    void openTarget() override { std::cout << "    打开 output.csv\n"; }
    void writeHeader() override { std::cout << "    写入表头：name,count\n"; }
    void writeRow(const std::pair<std::string, int> &row) override
    {
        std::cout << "    " << row.first << "," << row.second << "\n";
    }
    void closeTarget() override { std::cout << "    关闭 output.csv\n"; }
    void writeFooter() override { std::cout << "    追加行数统计\n"; }
};

class JsonExporter : public DataExporter
{
protected:
    void openTarget() override { std::cout << "    开始输出 JSON 文本\n"; }
    void writeRow(const std::pair<std::string, int> &row) override
    {
        std::cout << "    {\"name\":\"" << row.first << "\",\"count\":" << row.second << "}\n";
    }
    void closeTarget() override { std::cout << "    输出结束\n"; }
};

} // namespace

void demo21_template_method()
{
    std::cout << "\n[21] 模板方法模式 Template Method —— 数据导出\n";

    std::vector<std::pair<std::string, int>> rows{{"苹果", 12}, {"香蕉", 7}, {"橙子", 20}};

    std::cout << "  CSV 导出：\n";
    CsvExporter csv;
    csv.exportData(rows);

    std::cout << "  JSON 导出：\n";
    JsonExporter json;
    json.exportData(rows);

    std::cout << "  说明：骨架在父类的非虚 exportData 中，子类只实现 open/writeRow/close，顺序无法被破坏。\n";
}
