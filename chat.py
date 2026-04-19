from openai import OpenAI
'''
'''
def promptChat(prompt):
    client = OpenAI(api_key= "")

    response = client.responses.create(
        model="gpt-5.4",
        input= prompt
    )
    return(response.output_text)
