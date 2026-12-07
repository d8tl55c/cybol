# '/ '\_
# -| -_ -) -/
# ,=
# (
# <' <-
# ['- [, [,-
# L'
# /_'
# |..' |-* |' |-'
# _'| _|
# ;-
# *-| *(
# "/,
# >.
### strategy 1: LR translator.
### on seeing start char, expect one of few next char.
### if next char does not exist, throw error.
def decode_1(cybol):
    englishText = ""

    startChar=["'","-",",","(","<","[","L","/","|","_",";","*","\"",">"]
    nextChar=[
        ["/","\\"], # char ' expects / or \ next
        ["|","_",")","/"], # char - expects | or _ or ) or /
        ["="], # char , expects =
        [], # char ( expects nothing
        ["'", "-"], # char < expects ' or -
        [] # char [ expects ' or , unless next is ,-
        # char L                    .....
        # char /                     ...
        # char |                      .
        # char _                    oh. it is ambiguous for P + startChar(-)
        # char ;                    pc, pd, pj, pk
        # char *
        # char "
        # char >
        ]

    for i in range(len(cybol)):
        pass
    
    return englishText

### TODO: issues with str formatting and y...
###       cybol uses " and ' in its letters, confusing the parser.
### [~] - try converting all cipherchars to '''?
### '---- result: FAIL, return statement will pick only " or '.
### [x] - hey wait are the quotes preserved in files-?
### '---- result: YES!
def encode(englishText):
    cybol = ""
    idx = -1

    alphabet=["a","b","c","d","e","f","g",
              "h","i","j","k","l","m","n",
              "o","p","q","r","s","t","u",
              "v","w","x","y","z",         "'","?","!"]
    cipher=["'/","'\\_","-|","-_",",=","(","<'",
            "['-","L'","-)","-/","/_'","|..'","_'|",
            "|-•","[,",";-","•-|","[,-","|'","_|",
            "|-'","<-","•(",'''"/,''',">.",   "'","?","!"]

    for i in range(len(englishText)):
        # add 2 spaces for invalid chars
        # if char in alphabet, match to cybol letter
        # if char capitalized, duplicate first cybol symbol
        idx = -1
        nextIn = ""
        try:
            idx = alphabet.index(englishText[i].lower())
        except ValueError:
            pass
        if idx == -1:
            cybol += "  "
        else:
            if englishText[i].isupper():
                nextIn += cipher[idx][0]
            nextIn += cipher[idx]

            #print(nextIn)
            cybol += nextIn

    outfile = open('cybol-out.txt', 'w')
    outfile.write(cybol)
    outfile.close()
    print("file written to {}/cybol-out.txt".format(__file__[:-9]))
    return

# fact: "\"" == '"'
#   and "'" == '\''

def main():
    
    return ''' "/,,=/_'/_'|-*<- '''
