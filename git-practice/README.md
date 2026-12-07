# Git 基础操作练习

本仓库记录了《Git 基础操作练习》作业的完整过程：从查看仓库状态、添加文件到暂存区、提交到本地仓库，到编写 `.gitignore`、创建与合并分支，最后查看提交记录。

- 仓库地址：<https://github.com/LuvR3m/Kingsoftwork>
- 主分支：`main`
- 完成日期：2026-12-07

## 一、本次完成的 Git 操作

| 序号 | 操作 | 说明 |
| --- | --- | --- |
| 1 | `git status` | 打开仓库先确认状态，确保开始前工作区干净 |
| 2 | 新建目录与文件 | 创建 `git-practice/`、`git-practice/notes/`、`git-practice/screenshots/`，编写学习笔记 |
| 3 | `git add` + `git commit` | 将学习笔记加入暂存区并完成第 1 次提交 |
| 4 | 编写 `.gitignore` | 在仓库根目录新增忽略规则并完成第 2 次提交 |
| 5 | `git switch -c git-practice` | 基于 `main` 创建并切换到练习分支 |
| 6 | 修改笔记 + 提交 | 在分支上补充 Git 分支相关内容，完成第 3 次提交 |
| 7 | `git switch main` + `git merge --no-ff` | 回到主分支合并练习分支，保留合并提交 |
| 8 | `git log --oneline --graph` | 查看提交历史，确认共有 4 次提交（含 1 次合并提交） |
| 9 | `git status` | 最终确认工作区干净 |

## 二、commit message 记录（共 4 条）

| 提交 | 说明 |
| --- | --- |
| `e22e7fa` | `docs: 添加 Git 练习笔记` |
| `51ca099` | `chore: 添加 Git 忽略规则` |
| `c477198` | `docs: 补充 Git 分支学习笔记`（在 `git-practice` 分支上） |
| `68e3ffb` | `merge: 合并 git-practice 分支到 main` |

说明：每次提交只对应一个明确操作，提交信息采用 `类型: 说明` 的约定式格式，避免使用 `test`、`update` 之类的无意义描述。

## 三、分支创建和合并过程

```bash
# 1. 从 main 创建并切换到练习分支
git switch -c git-practice

# 2. 在分支上修改笔记并提交
git add git-practice/notes/git-practice.md
git commit -m "docs: 补充 Git 分支学习笔记"

# 3. 切回主分支
git switch main

# 4. 合并练习分支（--no-ff 保留合并提交，便于查看分支合并点）
git merge --no-ff git-practice -m "merge: 合并 git-practice 分支到 main"
```

合并后的历史结构：

```
*   68e3ffb merge: 合并 git-practice 分支到 main
|\
| * c477198 docs: 补充 Git 分支学习笔记
|/
* 51ca099 chore: 添加 Git 忽略规则
* e22e7fa docs: 添加 Git 练习笔记
```

本次合并没有产生冲突：分支上的修改只涉及笔记文件的新增段落，主分支在此期间没有改动同一位置。

## 四、.gitignore 中添加的规则

```gitignore
node_modules/
dist/
.env
*.log
```

| 规则 | 原因 |
| --- | --- |
| `node_modules/` | 依赖目录体积大，且可通过 `npm install` 等命令按 `package.json` 重新生成 |
| `dist/` | 构建产物，可由源码重新构建，提交后容易产生无意义差异 |
| `.env` | 环境变量文件常包含密钥、数据库密码等敏感信息，绝不能进入版本库 |
| `*.log` | 日志文件体积大、内容随时变化，对版本追溯没有价值 |

## 五、本次练习的收获

1. **理解了三个区域的分工**：工作区是编辑的地方，暂存区是"准备提交的清单"，本地仓库才是真正的历史记录。`git add` 与 `git commit` 分离，才能把一次改动拆成多个有逻辑的提交。
2. **养成了先看状态的习惯**：`git status` 在每次操作前后都能提供明确反馈，避免误提交或漏提交。
3. **掌握了分支的完整生命周期**：创建 → 切换 → 在分支上提交 → 切回主分支 → 合并 → 查看历史。
4. **理解了合并的两种形态**：快进合并只是移动指针，`--no-ff` 会生成合并提交，历史更清晰，适合团队协作时保留功能分支的边界。
5. **认识到 `.gitignore` 的重要性**：把依赖、构建产物、密钥和日志排除在版本库之外，仓库才干净、安全、可维护。
6. **提交信息是写给未来的人看的**：清晰的 commit message 能让历史自带说明，回滚和排查时事半功倍。
