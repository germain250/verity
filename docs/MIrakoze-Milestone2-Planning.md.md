> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   Verity
  
**What does your program currently do? (1–3 sentences)**   
→ With Verity you can create an account, log into that account create, list, update and delete an expense and an income, view aggregated Financial Summary and recent transactions. You can also set Budget per expense category and manage it and manage group expenses.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   Right now, a user can create an account, log into that account, create, list, update and delete expenses and incomes, view aggregated Financial Summary and recent transactions, create& manage and associate budgets to expense categories and may logout if they need to.
  
**What is NOT working or incomplete?**   
→   Group and User Preferences are incomplete right now
  
**What feels confusing or messy in your code?**   
→ I chose to make App class the entry but based on the scale of the project it is 1.2k-ish lines, It yarns for refactor

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Group Finance management
  
**What does this feature do?**   
→   It extends personal finance management into Group shared expenses. It allows someone to belong to multiple groups and contributes to the expenses put forward buy the group
  
**Why is this feature important?**   
→   While Personal Finance comes first, people often find themselves wanting to track how much they spend on outings with friends or roommates that definitly need to split utilities bills and such.
  
---
### Feature 2  
**Name:**   
→   Account Settings and Preferences
  
**What does this feature do?**   
→   allows users to customize the theming/spacing of their console application and enable/disable sound feedbacks
  
**Why is this feature important?**   
→   It improves the User Experience and accessibility.
  
---
  
### Feature 3 (optional)  
**Name:**   
→   Animation and Font change
  
**What does this feature do?**   
→   Changing the font from a default console font to something that gives a personality to my application and simulating some activities through short animations.
  
**Why is this feature important?**   
→   Gives life to the text in the console and simulate an experience
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   I will need to create new classes. I plan to introduce GroupTransaction class which extends Expense class which also derives from Transaction class. The GroupTransaction will add some group related properties and behaviors to Expense class. I plan on also introducing the Controller classes/ namespace as I see fit to try and refactor the App class which grow very big from owning virtually everything.
  
**Will you modify any existing classes? How?**   
→   I will modify App class. right now it house virtually everything which made it 1000+ lines, I intend on introducing someway to refactor it and make it maintainable if possible.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   2D vectors, vectors, maps mainly
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   Program Starts With a guest menu showing Login, Join Verity, About Verity and Exit options
2. User chooses →   About Verity, a brief text displays of what verity is, Choose Join Verity moves through login details collection and account creation, choose Login give out same credentials used => Acount created and they are on the main menu with options replacing modules/features of Verity
3. Program responds →   For Menu Options describing Creating/Updating a record, the program responds with inputs and upon create confirmation the program responds with successful creation or error
4. Loop/next step →   The Program returns to the main meny after every action
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→   Improve the language prompt and tailor it to the Finance as a sector
  
- Better error handling:   
→   Get every edge case I think of handled in a way that provides the user with minimal friction and clearer next step without loosing all the progress
  
- Improved menu/navigation:   
→   I have almost 3 level menu, and every time someone is on the 3rd level and complete an action the system responds and get them back to the main menu, I want to fix it such that they are brought back to that same 3rd level, and I want certain actions to auto-navigate the user, for instance after creating an expense the user would likely want the confirmation that It has been created and auto navigation to the actual display of other expenses.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   Refactoring my 1500 lines App.cpp is the challenge I don't want to face but I will definitely face it anyway.
  
**What is your plan if you get stuck?**   
→   Before I get started I will make a research on how tos and when I get stuck again I will make extra research.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   Explore some libraries to help with dates and better working in the console environment
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→   Tutorial
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [ ]   Invite Users to join a group and Join group functionality
- [ ]   Create a Group expense and auto creating A corresponding expense for User
- [ ]   Set User Preferences
- [ ]   User Information Management
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.