# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## Project & Portifolio

- **Mugisha Irakoze**
- **11/30/2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- [ cls ]: Clear the Screen
- [ cd ]: Print the "Working Directory"
- [ dir ]: List files and folders
- [ dir /a ]: List files and folders, including invisible files
- [ dir /a /-c ]: List all files and folders, in human readable form
- [ cd path/to/directory ]: Change directory
- [ cd \ ]: Change directory, go to root directory
- [ cd /d userprofile ]: Change directory and go to user home directory
- [ cd .. ]: Change directory, go up one folder level
- [ cd ../../ ]: Change directory, go up two folder levels
- [ cd /d userprofile/Desktop ]: Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

[ Typing cd followed by a space then drag in a folder auto complete with the absolute path of the dropped folder and clicking enter navigate to that same dragged folder in terminal ]

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

### Local version control

It is a type of version control where changes are tracked inside a single computer's database. It's common limitation is that it is still difficult for teams to collaborate because changes reside on a single machine. If the local disk is fails the entire version history is lost.

### Centralized version control

This type introduces a central server to manage and store all versions. It solves the collaboration pitfall of the Local Version Control System because now a number of clients are given the ability to checkout the files from this central place. This also have a pitfall because a central server means a single point of failure, the central server fails and the entire work of the team may be lost.

### Distributed Version Control

In distributed version control each developer have a complete copy of the repository including the entire history of changes overtime. If the main server dies, a copy from the client could be used to restore the progress and the entire version history. 

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- [ git clone -optional_branch repository_url ]: Clone a repository
- [ git config --global -u username ]: Set-up a global user name
- [ git config --global -e email ]: Set-up a global email address (to match my GitHub account email)
- [ git status ]: Shows the current state of your directory and staging area
- [ git add . ]: Add modified files to the next commit
- [ git commit -m "message" ]: Make a commit with a new message
- [ git log ]: Show my commit history
- [ git --help ]: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

The steps I follow are:

1. Sign in to my GitHub account.
2. Create a new repository or open an existing repository.
3. Click the Code button, select HTTPS, and copy the
   repository URL.
4. Open Terminal and navigate to the directory where
   I want to store the project.
5. Clone the repository using:

   ```bash
   git clone https://github.com/username/repository.git
   ```

6. Navigate into the cloned repository:

   ```bash
   cd repository
   ```

7. Verify the remote connection:

   ```bash
   git remote -v
   ```

8. After making changes, stage, commit, and push them
   to GitHub:

   ```bash
   git add .
   git commit -m "Describe the changes made"
   git push origin main
   ```

9. Authenticate when required using Git Credential
   Manager or a GitHub Personal Access Token.

GitHub does not support regular account passwords for
Git authentication over HTTPS.

If I already have an initialized local repository,
I can connect it to GitHub without cloning it using:

```bash
git remote add origin https://github.com/username/repository.git
git branch -M main
git push -u origin main
```

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
The `.gitignore` file specifies files and directories that Git should not track. It helps keep repositories organized by excluding generated files, temporary files, local configurations, and potentially sensitive information.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
The `.DS_Store` file is automatically generated by macOS to store folder-specific information, such as icon positions and display preferences. 
It does not contribute to the functionality of a project and may introduce unnecessary changes when collaborating with developers using different operating systems.

- What other file or folder would you want to add to a .gitignore file and why?

For my C++ project I would put in .gitignore
- `.vs/` because it contains local Visual Studio Settings and cache files
- `Debug/` | Contains generated debug build files. |  <br>
<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

I particularly find the official Git documentation and GitHub Docs helpful because they provide clear explanations and practical examples of how Git works.

Although I have had previous experience with Git and GitHub, understanding the concepts behind version control and how different commands affect the working directory, staging area, and repository helps me use these tools more intentionally throughout my project.

**Terminal Commands**  
[Windows CMD Commands Cheat Sheet](https://serverspace.io/support/help/windows-cmd-commands-cheat-sheet/)
**Three Types of Version Control**  
[What Is Version Control | Definition, Types & Benefits |](https://www.someaddress.com/full/url/](https://rhodecode.com/blog/what-is-version-control-definition-types-benefits-rhodecode/))

**Git Commands**  
[Site Address](https://www.someaddress.com/full/url/)

**Connecting to GitHub using Terminal**  
[GIT CHEAT SHEET](https://www.someaddress.com/full/url/](https://education.github.com/git-cheat-sheet-education.pdf))

**Using .gitignore and Why it's Important**  
[Why Should I use .gitignore](https://www.someaddress.com/full/url/](https://stackoverflow.com/questions/13675216/why-should-i-use-gitignore)
