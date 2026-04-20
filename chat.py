from openai import OpenAI
'''
Chat_token.txt must be made and added to the .gitignore if you want this to run on your local system
'''
def promptChat(prompt):

    with open("Chat_token.txt", "r") as file:
        token = file.read()

    client = OpenAI(api_key= str(token))
    response = client.responses.create(
        model="gpt-5.4",
        input= prompt
    )
    return(response.output_text)
