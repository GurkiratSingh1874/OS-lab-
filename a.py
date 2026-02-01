def getMaxPairs(s):
    max_pairs = 0  
    count = 0      
    
    for i in range(len(s) - 1):
        if s[i] == s[i + 1]:  
            count += 1
        else:
            max_pairs += count // 2
            count = 0  
            
    max_pairs += count // 2  
    return max_pairs

