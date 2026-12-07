# Git 练习笔记

> 记录本次 Git 基础操作练习中的核心概念与操作理解。

## 一、Git 的作用

Git 是一个分布式版本控制系统，主要作用包括：

1. **记录历史**：每次提交都会保存一个完整的项目快照，可以随时查看"谁在什么时候改了什么"。
2. **版本回退**：改错或需要对比旧版本时，可以回退到任意一次提交。
3. **分支并行开发**：不同功能、不同修复可以各开分支，互不干扰，最后再合并。
4. **多人协作**：通过远程仓库（如 GitHub）同步提交，方便多人同时开发。
5. **可追溯**：提交信息、差异、责任人都有记录，便于排查问题。

## 二、工作区、暂存区、本地仓库的区别

| 区域 | 位置 | 含义 |
| --- | --- | --- |
| 工作区（Working Directory） | 磁盘上的项目文件 | 当前实际编辑的文件内容，改动后还只是"修改"，未被 Git 记录 |
| 暂存区（Staging Area / Index） | `.git/index` | 执行 `git add` 后，被登记为"下次要提交"的内容快照 |
| 本地仓库（Local Repository） | `.git/objects` | 执行 `git commit` 后，暂存区内容被打包成一次提交，永久保存在本地 |

内容流转关系：

```
工作区 --git add--> 暂存区 --git commit--> 本地仓库 --git push--> 远程仓库
```

三者分离的好处是：可以只把一部分改动放进暂存区，分多次、按逻辑提交，而不是把所有改动一次性混在一起。

## 三、git status 的作用

`git status` 用于查看当前仓库状态，包括：

- 当前所在分支，以及本地分支是否领先/落后远程；
- 哪些文件被修改但未暂存（`Changes not staged for commit`）；
- 哪些文件已暂存、等待提交（`Changes to be committed`）；
- 哪些文件是 Git 从未跟踪的新文件（`Untracked files`）；
- 当前是否有未完成的合并、冲突等特殊状态。

建议在每次 `add`、`commit`、`merge` 前后都执行一次，确认操作结果符合预期。

## 四、git add 的作用

`git add` 把工作区中的改动登记到暂存区，即"挑选"下一次提交要包含的内容：

- `git add 文件名`：只暂存指定文件；
- `git add .`：暂存当前目录下的所有改动（包括新增文件）；
- `git add -p`：按代码块选择性暂存，适合一次改动中包含多个独立逻辑时。

注意：`git add` 只是放入暂存区，**还没有产生提交记录**，需要再执行 `git commit`。

## 五、git commit 的作用

`git commit` 把暂存区中的内容打包成一个提交（commit），写入本地仓库：

- 生成唯一的 commit id（哈希值）；
- 记录提交人、提交时间；
- 保存本次提交的说明（commit message）；
- 形成提交历史中的一个节点，可以回退、对比、合并。

常用写法：

```bash
git commit -m "docs: 添加 Git 练习笔记"
```

`-m` 直接在命令行写说明。commit message 应说明"这次提交做了什么"，常见的约定式前缀有 `feat:`、`fix:`、`docs:`、`chore:` 等。

## 六、本次练习中遇到的问题和解决方法

1. **克隆后 `git log` 报 "does not have any commits yet"**
   原因：仓库还是空的，没有任何提交。
   解决：先创建文件，完成首次 `git add` + `git commit` 后即可正常查看历史。

2. **提交时提示 "Author identity unknown"**
   原因：本地没有配置提交者姓名和邮箱。
   解决：执行 `git config user.name "LuvR3m"` 与 `git config user.email "LuvR3m@users.noreply.github.com"`（本次在仓库内配置，只对当前仓库生效）。

3. **空的 `screenshots/` 目录提交不上去**
   原因：Git 只跟踪文件，不跟踪空目录。
   解决：在目录中放一个 `.gitkeep` 占位文件，目录即可被提交。

4. **`git switch` 命令不存在**
   原因：老版本 Git 没有 `switch`。
   解决：改用 `git checkout -b 分支名`；本次环境为 Git 2.45.1，两种写法均可用，推荐语义更清晰的 `switch`。
