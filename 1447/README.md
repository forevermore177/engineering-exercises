结束后还要判断有没有多余！！（也算常见题型）
```cpp
            for (size_t i=0;i<cmd.size();i++){
                if (cmd[i]==' '){
                    if (temp.size()==0) continue;
                    _argv[cnt] = new char [temp.size()+1];
                    for (size_t j =0;j<temp.size();j++){
                        _argv[cnt][j]=temp[j];
                    }
                    _argv[cnt][temp.size()]='\0';
                    cnt++;
                    temp="";
                }
                else {
                    temp+=cmd[i];
                }
            }
            // 注意此处补充
            if (temp.size()!=0){
                _argv[cnt] = new char [temp.size()+1];
                for (size_t j =0;j<temp.size();j++){
                    _argv[cnt][j]=temp[j];
                }
                _argv[cnt][temp.size()]='\0';
            }
```