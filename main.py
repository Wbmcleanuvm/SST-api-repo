import subprocess
from chat import promptChat
from text_to_speech import textToSpeech
from subprocess import Popen, PIPE, check_output
'''
dependencies:
pip: vosk, openai, elevenlabs,python-dotenv
bash: winget install ffpmeg
'''
def runAudio():
    process = Popen('output/audioReader.exe', shell=True, stdout=PIPE, stderr=PIPE)
    stdout, stderr = process.communicate()

    if process.returncode != 0: # check for no errors
        print(f"There is an error in C++, Exit Code:  {stderr.decode()}")
    
    


def main():


    # #Runs audio Transcriber
    filename = "output/recording.wav"
    output = "Output.txt"
    # subprocess.run(f'vosk-transcriber -i {filename} -o {output}', shell = True)

    #read file input from text file and prompt chatgpt

    with open(output, "r") as file:
        content = file.read()

    # response = promptChat(content)
    # print(response)

    textToSpeech(content)
    




if __name__ == '__main__':
    main()