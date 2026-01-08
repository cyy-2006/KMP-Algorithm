#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QScrollBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , textIndex(0)
    , patternIndex(0)
    , currentState(KMPState::Idle)
    , kmpSearchStepState(0)
    , nextBuildI(0)
    , nextBuildJ(-1)
    , nextBuildComplete(false)
    , nextBuildStep(0)
    , currentCodeLine(-1)
{
    ui->setupUi(this);
    
    // 初始化格式
    initializeFormats();
    
    // 初始化代码显示
    initializeCodeDisplay();
    
    // 初始化NEXT数组表格
    ui->nextArrayTable->setColumnCount(2);
    ui->nextArrayTable->setHorizontalHeaderLabels(QStringList() << "索引" << "值");
    ui->nextArrayTable->horizontalHeader()->setStretchLastSection(true);
    ui->nextArrayTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->nextArrayTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    
    // 连接信号和槽
    connect(ui->buildNextButton, &QPushButton::clicked, this, &MainWindow::onBuildNextButtonClicked);
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartButtonClicked);
    connect(ui->nextStepButton, &QPushButton::clicked, this, &MainWindow::onNextStepButtonClicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetButtonClicked);
    
    updateStatus("等待输入");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initializeFormats()
{
    // 普通代码格式
    normalFormat.setForeground(QBrush(QColor(0, 0, 0)));
    normalFormat.setBackground(QBrush(QColor(255, 255, 255)));
    
    // 高亮代码格式
    highlightFormat.setForeground(QBrush(QColor(255, 255, 255)));
    highlightFormat.setBackground(QBrush(QColor(0, 120, 215)));
}

void MainWindow::initializeCodeDisplay()
{
    // 初始化NEXT数组构建代码
    nextCodeLines = {
        {1, "void buildNext() {", "函数开始"},
        {2, "    next[0] = -1;", "初始化next[0]"},
        {3, "    int i = 0, j = -1;", "初始化i和j"},
        {4, "    while (i < pattern.length() - 1) {", "循环条件判断"},
        {5, "        if (j == -1 || pattern[i] == pattern[j]) {", "字符匹配或j为-1"},
        {6, "            i++; j++;", "同时移动i和j"},
        {7, "            next[i] = j;", "设置next[i] = j"},
        {8, "        } else {", "字符不匹配"},
        {9, "            j = next[j];", "回退j到next[j]"},
        {10, "        }", "else结束"},
        {11, "    }", "while结束"},
        {12, "}", "函数结束"}
    };
    
    // 初始化KMP搜索代码
    kmpCodeLines = {
        {1, "int kmpSearch() {", "函数开始"},
        {2, "    int i = 0, j = 0;", "初始化i和j"},
        {3, "    while (i < text.length() && j < pattern.length()) {", "循环条件判断"},
        {4, "        if (j == -1 || text[i] == pattern[j]) {", "字符匹配或j为-1"},
        {5, "            i++; j++;", "同时移动i和j"},
        {6, "        } else {", "字符不匹配"},
        {7, "            j = next[j];", "回退j到next[j]"},
        {8, "        }", "else结束"},
        {9, "    }", "while结束"},
        {10, "    if (j == pattern.length()) {", "匹配成功判断"},
        {11, "        return i - j;", "返回匹配位置"},
        {12, "    }", "if结束"},
        {13, "    return -1;", "未找到，返回-1"},
        {14, "}", "函数结束"}
    };
    
    // 显示NEXT数组构建代码
    QString codeText;
    for (const auto& line : nextCodeLines) {
        codeText += QString("%1: %2\n").arg(line.lineNumber, 2, 10, QChar(' ')).arg(line.code);
    }
    ui->codeDisplay->setPlainText(codeText);
}

void MainWindow::onBuildNextButtonClicked()
{
    pattern = ui->patternInput->text();
    if (pattern.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入模式串！");
        return;
    }
    
    // 重置状态
    nextArray.clear();
    nextArray.resize(pattern.length());
    nextBuildI = 0;
    nextBuildJ = -1;
    nextBuildComplete = false;
    nextBuildStep = 0;
    currentState = KMPState::BuildingNext;
    currentCodeLine = -1;
    
    // 初始化NEXT数组
    nextArray[0] = -1;
    
    // 显示NEXT数组构建代码
    QString codeText;
    for (const auto& line : nextCodeLines) {
        codeText += QString("%1: %2\n").arg(line.lineNumber, 2, 10, QChar(' ')).arg(line.code);
    }
    ui->codeDisplay->setPlainText(codeText);
    
    // 更新UI
    updateNextArrayTable();
    updatePatternDisplay();
    ui->nextStepButton->setEnabled(true);
    ui->startButton->setEnabled(false);
    ui->buildNextButton->setEnabled(false);
    
    updateStatus("开始构建NEXT数组");
}

void MainWindow::onStartButtonClicked()
{
    text = ui->textInput->text();
    pattern = ui->patternInput->text();
    
    if (text.isEmpty() || pattern.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入文本串和模式串！");
        return;
    }
    
    if (nextArray.isEmpty() || !nextBuildComplete) {
        QMessageBox::warning(this, "警告", "请先构建NEXT数组！");
        return;
    }
    
    // 重置搜索状态
    textIndex = 0;
    patternIndex = 0;
    currentState = KMPState::Searching;
    kmpSearchStepState = 0;
    currentCodeLine = -1;
    
    // 显示KMP搜索代码
    QString codeText;
    for (const auto& line : kmpCodeLines) {
        codeText += QString("%1: %2\n").arg(line.lineNumber, 2, 10, QChar(' ')).arg(line.code);
    }
    ui->codeDisplay->setPlainText(codeText);
    
    // 更新UI
    updateTextDisplay();
    updatePatternDisplay();
    ui->nextStepButton->setEnabled(true);
    ui->startButton->setEnabled(false);
    ui->buildNextButton->setEnabled(false);
    
    updateStatus("开始KMP搜索");
}

void MainWindow::onNextStepButtonClicked()
{
    if (currentState == KMPState::BuildingNext) {
        buildNextArrayStep();
    } else if (currentState == KMPState::Searching) {
        kmpSearchStep();
    }
}

void MainWindow::onResetButtonClicked()
{
    resetVisualization();
}

void MainWindow::onNextStepTimer()
{
    // 定时器触发的自动逐步执行
    onNextStepButtonClicked();
}

void MainWindow::buildNextArray()
{
    if (pattern.isEmpty()) return;
    
    nextArray.clear();
    nextArray.resize(pattern.length());
    nextArray[0] = -1;
    
    int i = 0, j = -1;
    while (i < pattern.length() - 1) {
        if (j == -1 || pattern[i] == pattern[j]) {
            i++;
            j++;
            nextArray[i] = j;
        } else {
            j = nextArray[j];
        }
    }
    
    updateNextArrayTable();
}

void MainWindow::buildNextArrayStep()
{
    if (nextBuildComplete) {
        updateStatus("NEXT数组构建完成");
        ui->nextStepButton->setEnabled(false);
        ui->startButton->setEnabled(true);
        return;
    }
    
    // 使用状态机控制执行流程
    switch (nextBuildStep) {
    case 0: // 执行第2行：初始化next[0]
        highlightCodeLine(2);
        nextArray[0] = -1;
        updateNextArrayTable();
        updateStatus("初始化: next[0] = -1");
        nextBuildStep = 1;
        break;
        
    case 1: // 执行第3行：初始化i和j
        highlightCodeLine(3);
        nextBuildI = 0;
        nextBuildJ = -1;
        updateStatus(QString("初始化: i = %1, j = %2").arg(nextBuildI).arg(nextBuildJ));
        nextBuildStep = 2;
        break;
        
    case 2: // 执行第4行：循环条件判断
        if (nextBuildI < pattern.length() - 1) {
            highlightCodeLine(4);
            updateStatus(QString("循环条件: i (%1) < pattern.length()-1 (%2)")
                         .arg(nextBuildI).arg(pattern.length() - 1));
            nextBuildStep = 3;
        } else {
            // 循环结束
            highlightCodeLine(11);
            nextBuildComplete = true;
            updateStatus("NEXT数组构建完成！");
            ui->nextStepButton->setEnabled(false);
            ui->startButton->setEnabled(true);
        }
        break;
        
    case 3: // 执行第5行：判断条件
        highlightCodeLine(5);
        if (nextBuildJ == -1 || pattern[nextBuildI] == pattern[nextBuildJ]) {
            updateStatus(QString("判断: j==-1 或 pattern[%1]==pattern[%2]")
                        .arg(nextBuildI).arg(nextBuildJ));
            nextBuildStep = 4;
        } else {
            updateStatus(QString("判断: pattern[%1]!=pattern[%2]")
                        .arg(nextBuildI).arg(nextBuildJ));
            nextBuildStep = 6;
        }
        break;
        
    case 4: // 执行第6行：i++, j++
        highlightCodeLine(6);
        nextBuildI++;
        nextBuildJ++;
        updateStatus(QString("匹配: i++, j++, 现在 i=%1, j=%2")
                    .arg(nextBuildI).arg(nextBuildJ));
        nextBuildStep = 5;
        updatePatternDisplay();
        break;
        
    case 5: // 执行第7行：next[i] = j
        highlightCodeLine(7);
        nextArray[nextBuildI] = nextBuildJ;
        updateNextArrayTable();
        updateStatus(QString("赋值: next[%1] = %2")
                    .arg(nextBuildI).arg(nextBuildJ));
        nextBuildStep = 2; // 回到循环判断
        break;
        
    case 6: // 执行第9行：j = next[j]
    {
        highlightCodeLine(9);
        int oldJ = nextBuildJ;
        if (oldJ >= 0 && oldJ < nextArray.size()) {
            nextBuildJ = nextArray[oldJ];
        } else {
            nextBuildJ = -1;
        }
        updateStatus(QString("不匹配: j从 %1 回退到 next[%1] = %2")
                    .arg(oldJ).arg(nextBuildJ));
        nextBuildStep = 3; // 回到判断条件
        updatePatternDisplay();
        break;
    }
    }
}

void MainWindow::kmpSearch()
{
    if (text.isEmpty() || pattern.isEmpty()) return;
    
    int i = 0, j = 0;
    while (i < text.length() && j < static_cast<int>(pattern.length())) {
        if (j == -1 || text[i] == pattern[j]) {
            i++;
            j++;
        } else {
            j = nextArray[j];
        }
    }
    
    if (j == pattern.length()) {
        updateStatus(QString("找到匹配，位置: %1").arg(i - j));
    } else {
        updateStatus("未找到匹配");
    }
}

void MainWindow::kmpSearchStep()
{
    // 使用状态机控制执行流程
    switch (kmpSearchStepState) {
    case 0: // 执行第2行：初始化
        highlightCodeLine(2);
        textIndex = 0;
        patternIndex = 0;
        updateStatus(QString("初始化: i = %1, j = %2").arg(textIndex).arg(patternIndex));
        kmpSearchStepState = 1;
        break;
        
    case 1: // 执行第3行：循环条件判断
        highlightCodeLine(3);
        if (textIndex < text.length() && patternIndex < static_cast<int>(pattern.length())) {
            updateStatus(QString("循环条件: i (%1) < text.length() (%2) && j (%3) < pattern.length() (%4)")
                         .arg(textIndex).arg(text.length()).arg(patternIndex).arg(pattern.length()));
            kmpSearchStepState = 2;
        } else {
            // 循环结束
            highlightCodeLine(9);
            if (patternIndex == pattern.length()) {
                highlightCodeLine(10);
                highlightCodeLine(11);
                updateStatus(QString("匹配成功！位置: %1").arg(textIndex - patternIndex));
            } else {
                highlightCodeLine(13);
                updateStatus("未找到匹配");
            }
            ui->nextStepButton->setEnabled(false);
        }
        break;
        
    case 2: // 执行第4行：判断条件
        highlightCodeLine(4);
        if (patternIndex == -1 || text[textIndex] == pattern[patternIndex]) {
            updateStatus(QString("判断: j==-1 或 text[%1]==pattern[%2]")
                        .arg(textIndex).arg(patternIndex));
            kmpSearchStepState = 3;
        } else {
            updateStatus(QString("判断: text[%1]!=pattern[%2]")
                        .arg(textIndex).arg(patternIndex));
            kmpSearchStepState = 5;
        }
        break;
        
    case 3: // 执行第5行：i++, j++
        highlightCodeLine(5);
        textIndex++;
        patternIndex++;
        updateStatus(QString("匹配: text[%1] == pattern[%2], i=%3, j=%4")
                    .arg(textIndex - 1).arg(patternIndex - 1).arg(textIndex).arg(patternIndex));
        
        // 检查是否匹配成功
        if (patternIndex == static_cast<int>(pattern.length())) {
            kmpSearchStepState = 6;
        } else {
            kmpSearchStepState = 1; // 回到循环判断
        }
        updateTextDisplay();
        updatePatternDisplay();
        break;
        
    case 5: // 执行第7行：j = next[j]
    {
        highlightCodeLine(7);
        int oldJ = patternIndex;
        if (oldJ >= 0 && oldJ < nextArray.size()) {
            patternIndex = nextArray[oldJ];
        } else {
            patternIndex = -1;
        }
        updateStatus(QString("不匹配: j从 %1 回退到 next[%1] = %2")
                    .arg(oldJ).arg(patternIndex));
        kmpSearchStepState = 1; // 回到循环判断
        updateTextDisplay();
        updatePatternDisplay();
        break;
    }
        
    case 6: // 匹配成功
        highlightCodeLine(10);
        highlightCodeLine(11);
        updateStatus(QString("匹配成功！位置: %1").arg(textIndex - patternIndex));
        ui->nextStepButton->setEnabled(false);
        break;
    }
}

void MainWindow::updateTextDisplay()
{
    ui->textDisplay->setHtml(generateTextDisplay());
}

void MainWindow::updatePatternDisplay()
{
    ui->patternDisplay->setHtml(generatePatternDisplay());
}

void MainWindow::updateNextArrayTable()
{
    ui->nextArrayTable->setRowCount(nextArray.size());
    for (int i = 0; i < nextArray.size(); i++) {
        QTableWidgetItem* indexItem = new QTableWidgetItem(QString::number(i));
        QTableWidgetItem* valueItem = new QTableWidgetItem(QString::number(nextArray[i]));
        
        // 高亮当前构建的位置
        if (currentState == KMPState::BuildingNext && i == nextBuildI) {
            indexItem->setBackground(QBrush(QColor(255, 255, 0)));
            valueItem->setBackground(QBrush(QColor(255, 255, 0)));
        }
        
        ui->nextArrayTable->setItem(i, 0, indexItem);
        ui->nextArrayTable->setItem(i, 1, valueItem);
    }
}

void MainWindow::highlightCodeLine(int line)
{
    QTextEdit* codeEdit = ui->codeDisplay;
    QTextDocument* doc = codeEdit->document();
    
    // 清除之前的高亮
    QTextCursor cursor(doc);
    cursor.select(QTextCursor::Document);
    cursor.setCharFormat(normalFormat);
    
    // 高亮当前行
    QStringList lines = codeEdit->toPlainText().split('\n');
    for (int i = 0; i < lines.size(); i++) {
        QString lineText = lines[i];
        if (lineText.trimmed().isEmpty()) continue;
        
        // 提取行号
        int lineNum = -1;
        if (lineText.contains(':')) {
            QString numStr = lineText.split(':').first().trimmed();
            bool ok;
            lineNum = numStr.toInt(&ok);
            if (!ok) lineNum = -1;
        }
        
        if (lineNum == line) {
            // 找到目标行，高亮它
            QTextCursor lineCursor(doc);
            lineCursor.movePosition(QTextCursor::Start);
            for (int j = 0; j < i; j++) {
                lineCursor.movePosition(QTextCursor::Down);
            }
            lineCursor.movePosition(QTextCursor::StartOfLine);
            lineCursor.movePosition(QTextCursor::EndOfLine, QTextCursor::KeepAnchor);
            lineCursor.setCharFormat(highlightFormat);
            
            // 滚动到当前行
            codeEdit->setTextCursor(lineCursor);
            codeEdit->ensureCursorVisible();
            
            currentCodeLine = line;
            break;
        }
    }
}

void MainWindow::updateStatus(const QString& status)
{
    ui->statusLabel->setText("状态: " + status);
}

QString MainWindow::generateTextDisplay()
{
    QString html = "<div style='font-family: monospace; font-size: 16px;'>";
    
    // 显示索引
    html += "<div style='margin-bottom: 5px;'>";
    for (int i = 0; i < text.length(); i++) {
        html += QString("<span style='padding: 5px;'>%1</span>").arg(i);
    }
    html += "</div>";
    
    // 显示字符
    html += "<div>";
    for (int i = 0; i < text.length(); i++) {
        QString bgColor = "white";
        QString textColor = "black";
        
        if (currentState == KMPState::Searching && i == textIndex) {
            bgColor = "#FF6B6B"; // 红色背景表示当前位置
            textColor = "white";
        }
        
        html += QString("<span style='padding: 5px; background-color: %1; color: %2; border: 1px solid #ccc;'>%3</span>")
                .arg(bgColor).arg(textColor).arg(text[i]);
    }
    html += "</div>";
    
    html += "</div>";
    return html;
}

QString MainWindow::generatePatternDisplay()
{
    QString html = "<div style='font-family: monospace; font-size: 16px;'>";
    
    if (pattern.isEmpty()) {
        html += "</div>";
        return html;
    }
    
    // 显示索引
    html += "<div style='margin-bottom: 5px;'>";
    for (int i = 0; i < pattern.length(); i++) {
        html += QString("<span style='padding: 5px;'>%1</span>").arg(i);
    }
    html += "</div>";
    
    // 显示字符
    html += "<div>";
    for (int i = 0; i < pattern.length(); i++) {
        QString bgColor = "white";
        QString textColor = "black";
        
        if (currentState == KMPState::BuildingNext && i == nextBuildI) {
            bgColor = "#4ECDC4"; // 青色背景表示构建NEXT时的当前位置
            textColor = "white";
        } else if (currentState == KMPState::Searching && i == patternIndex) {
            bgColor = "#FF6B6B"; // 红色背景表示搜索时的当前位置
            textColor = "white";
        } else if (currentState == KMPState::BuildingNext && i == nextBuildJ) {
            bgColor = "#95E1D3"; // 浅青色背景表示构建NEXT时的j位置
            textColor = "black";
        }
        
        html += QString("<span style='padding: 5px; background-color: %1; color: %2; border: 1px solid #ccc;'>%3</span>")
                .arg(bgColor).arg(textColor).arg(pattern[i]);
    }
    html += "</div>";
    
    html += "</div>";
    return html;
}

void MainWindow::resetVisualization()
{
    textIndex = 0;
    patternIndex = 0;
    currentState = KMPState::Idle;
    nextBuildI = 0;
    nextBuildJ = -1;
    nextBuildComplete = false;
    nextBuildStep = 0;
    kmpSearchStepState = 0;
    currentCodeLine = -1;
    
    nextArray.clear();
    
    // 清除代码高亮
    QTextCursor cursor(ui->codeDisplay->document());
    cursor.select(QTextCursor::Document);
    cursor.setCharFormat(normalFormat);
    
    // 更新UI
    updateTextDisplay();
    updatePatternDisplay();
    updateNextArrayTable();
    ui->codeDisplay->clear();
    
    ui->nextStepButton->setEnabled(false);
    ui->startButton->setEnabled(true);
    ui->buildNextButton->setEnabled(true);
    
    updateStatus("已重置");
}
