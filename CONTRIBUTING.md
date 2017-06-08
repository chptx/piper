# Merge Request Process

## Create a fork repository of the project PIPER/application:

First you need to fork the repository into your own account. You can do that simply by clicking the fork button on the gitlab interface (https://gitlab.inria.fr/piper/application/forks/new).

Then, clone the repository:

    git clone git@gitlab.inria.fr:username/forkname.git

To make the update of the forked repository easier, you have to setup the piper master branch as the upstream of your cloned fork.

    git remote add upstream git@gitlab.inria.fr:piper/application.git

Then, to update your fork with the upstream piper master branch:

    git pull upstream master
    git push -u origin master

Once it's done, your fork repository is configured. 

## Create a new pull request:

The first step is to create a branch from the HEAD of your forked repository.
If your intention is to fix an issue, please name the branch "issueXX".

    git branch your_branch_name
    git checkout your_branch_name

Implement your modifications in this new branch, and then push this branch on your online repository. If not already existing, write a test that hightlights the fix or improvements.

    git push -f origin your_branch_name
  
(without -f option if the branch already exists online, and you just want to update it).

**Check that all tests are succesfully passed before submitting a merge request**


Once your branch is updated online, go to the branches webpage on the gitlab interface, select the branch you want to push as a merge request and press the push button.

**Check if the ‘close after merge’ check box is checked and the default push repository for the merge request is piper/aplication (not your fork repository).**

The merge request title should describe the change you want to make. If your intention is to fix an issue, please add “Fix #xx” in the comment of the pull request to automatically close the issue when the request is merged.

## Rebase on top of ‘master’

To facilitate the merge and to avoid having to handle the possible conflicts, it is recommended to rebase your “your_branch_name” on top of “master” before pushing the merge request button.

Just go at the HEAD of your “your_branch_name” branch and rebase it:

    git checkout your_branch_name
    git rebase master

Then force push on your origin

    git push --force origin your_branch_name

Then push the button merge request.

