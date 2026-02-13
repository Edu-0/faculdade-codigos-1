import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

"""Trazendo o arquivo .csv para a variável dados e tratando o gdp_for_year para transformar em inteiro."""

dados = pd.read_csv("sro1985_2016.csv")
dados[" gdp_for_year ($) "] = dados[" gdp_for_year ($) "].str.replace(",", "").astype(int)
dados.fillna(0, inplace=True) # Transformando NaN para 0

"""Calculando a média e desvio padrão de todas as colunas numéricas:"""

media_suicides = dados["suicides_no"].mean()
desvio_suicides = dados["suicides_no"].std()

media_population = dados["population"].mean()
desvio_population = dados["population"].std()

media_gdp_per_capita = dados[" gdp_for_year ($) "].mean()
desvio_gdp_per_capita = dados[" gdp_for_year ($) "].std()

media_gdp_for_year = dados["gdp_per_capita ($)"].mean()
desvio_gdp_for_year = dados["gdp_per_capita ($)"].std()

media_suicides_per_100k = dados["suicides/100k pop"].mean()
desvio_suicides_per_100k = dados["suicides/100k pop"].std()

print(f"Média de suicídios: {media_suicides} | Desvio padrão: {desvio_suicides}")
print(f"Média da população: {media_population} | Desvio padrão: {desvio_population}")
print(f"Média de suicídios por 100k: {media_suicides_per_100k} | Desvio padrão: {desvio_suicides_per_100k}")
print(f"Média do PIB do ano: {media_gdp_for_year} | Desvio padrão: {desvio_gdp_for_year}")
print(f"Média do PIB per capita: {media_gdp_per_capita} | Desvio padrão: {desvio_gdp_per_capita}")

"""Usando um filtro simples para retirar os dados do Brasil, que é o que nos interessa, após isso, dos EUA e Japão:"""

dados_brasil = dados[dados["country"] == "Brazil"]
print(dados_brasil)
dados_jp = dados[dados["country"] == "Japan"]
print(dados_jp)

"""Achei interessante trazer o número de suicídios masculinos do ano de 2008 à 2015, que inicia na crise imobiliaria em 2008, e que chega no Brasil os seus efeitos em 2014, pois em tempos de crise, o índice tende a aumentar."""

dados_brasil_2008_2015 = dados_brasil[(dados["sex"] == "male") & (dados["year"] >= 2008) & (dados["year"] <= 2015)]
print(dados_brasil_2008_2015)

"""Agora com a soma de cada ano e adicionando em um gráfico, é visível que o número de suicídios apenas tende a aumentar:"""

soma_suicidios_br = dados_brasil_2008_2015.groupby("year")["suicides_no"].sum()
soma_suicidios_br.plot(title="Suicídios no Brasil (2008-2015)")
plt.savefig("grafico1.png")
plt.show()

"""É interessante comparar com o Japão nesse mesmo intervalo de tempo, que sempre foi famoso pelos seus altos índices de suicídio, mas que na verdade, com o tempo, vem diminuindo:"""

dados_jp_2008_2015 = dados_jp[(dados["sex"] == "male") & (dados["year"] >= 2008) & (dados["year"] <= 2015)]

soma_suicidios_jp = dados_jp_2008_2015.groupby("year")["suicides_no"].sum()
soma_suicidios_jp.plot(title="Suicídios no Japão (2008-2015)")
plt.savefig("grafico2.png")
plt.show()

"""Porém, ainda apresenta números insatisfatórios, visto que ainda são muito maiores que o do Brasil (1985 a 2015):"""

soma_suicidios_jp = dados_jp.groupby("year")["suicides_no"].sum().reset_index()
soma_suicidios_br = dados_brasil.groupby("year")["suicides_no"].sum().reset_index()

print(soma_suicidios_jp.columns)

soma_suicidios_jp.rename(columns={"index": "year"}, inplace=True)
soma_suicidios_br.rename(columns={"index": "year"}, inplace=True)
soma_suicidios_jp.rename(columns={"suicides_no": "suicidios_japao"}, inplace=True)
soma_suicidios_br.rename(columns={"suicides_no": "suicidios_brasil"}, inplace=True)

comparacao = pd.merge(soma_suicidios_jp, soma_suicidios_br, on="year", how="outer")

comparacao = comparacao[["year", "suicidios_japao", "suicidios_brasil"]]

print(comparacao)

comparacao.set_index("year", inplace=True) # Define a coluna year como índice
comparacao.plot.bar(figsize=(10, 6)) # Tamanho da barra e figura
plt.title("Comparação BR/JP")
plt.xlabel("Ano")
plt.ylabel("Número de suicídios") # Os 3 estão adicionando títulos
plt.xticks(rotation=45) # Rotaciona os valores dos anos (X)
plt.tight_layout() # Ajusta o tamanho para caber
plt.legend(["Japão","Brasil"])
plt.savefig("grafico3.png")
plt.show()

"""Salvando os dados filtrados do Japão e do Brasil para um .csv:"""

dados_brasil_2008_2015.to_csv("dados_brasil_2008_2015.csv", sep=";", index=False)
dados_jp_2008_2015.to_csv("dados_japao_2008_2015.csv", sep=";", index=False)

comparacao.to_csv("comparacao_br_jp.csv", sep=";", index=False)

"""Um interessante gráfico, agora de pizza que ilustra o número de suicídios por geração.
Nota-se que a geração dos Baby Boomers e Silenciosa foram os mais afetados pelo suicídio, isso se deve a crises, ofuscamento (No caso da geração silenciosa) e entre outros motivos que podem ter levado à um número maior de suicídio.
"""

soma_suicidios_geracao = dados.groupby("generation")["suicides_no"].sum()

plt.figure(figsize=(10,6))

plt.pie(soma_suicidios_geracao, labels=soma_suicidios_geracao.index, autopct="%1.1f%%", startangle=140)
plt.title("Gráfico do Suicídio por Gerações", pad=30, fontsize=14)
plt.axis("equal")
plt.tight_layout()
plt.savefig("grafico4.png")
plt.show()

"""Gráfico que ilustra a diferença no número de suicídios entre homens e mulheres:"""

suicidios_por_sexo = dados.groupby("sex")["suicides_no"].sum()

plt.figure(figsize=(8,6))

suicidios_por_sexo.plot(kind="bar", color=["pink", "blue"])
plt.title("Total de Suicídios Dividido por Sexo (2008-2015)", pad=20)
plt.tight_layout()
plt.savefig("grafico5.png")
plt.show()

"""Gráfico que ilustra a diferença no número de suicídios entre homens e mulheres *por geração*:"""

# Total suicídios por ano e sexo
suicidios_por_ano_sexo = dados.groupby(["year", "sex"])['suicides_no'].sum().unstack()

plt.figure(figsize=(10, 6))
suicidios_por_ano_sexo.plot(kind="bar", color=["orange", "blue"], stacked=False)
plt.title("Suicídios por Ano e Sexo (1985-2015)", pad=20)
plt.xlabel("Ano")
plt.ylabel("Número de Suicídios")
plt.xticks(rotation=45)
plt.legend(title="Sexo")
plt.tight_layout()
plt.savefig("grafico6.png")
plt.show()

# Total suicídios por geração e sexo
suicidios_por_geracao_sexo = dados.groupby(["generation", "sex"])['suicides_no'].sum().unstack()

plt.figure(figsize=(10, 6))
suicidios_por_geracao_sexo.plot(kind='bar', color=["orange", "blue"], stacked=False)
plt.title("Suicídios por Geração e Sexo (1985-2015)", pad=20)
plt.xlabel("Geração")
plt.ylabel("Número de Suicídios")
plt.xticks(rotation=45)
plt.legend(title="Sexo")
plt.tight_layout()
plt.savefig("grafico7.png")
plt.show()

suicidios_por_pais = dados.groupby("country")["suicides/100k pop"].mean()
suicidios_por_pais.plot(kind="bar", figsize=(12,6))
plt.title("Média de Suicídios por 100k habitantes por País")
plt.xlabel("País")
plt.ylabel("Média de Suicídios por 100k habitantes")
plt.tight_layout()
plt.savefig("grafico8.png")
plt.show()

media_suicidios_br = dados_brasil.groupby("year")["suicides_no"].mean()
media_suicidios_jp = dados_jp.groupby("year")["suicides_no"].mean()

plt.plot(media_suicidios_br.index, media_suicidios_br, label="Brasil")
plt.plot(media_suicidios_jp.index, media_suicidios_jp, label="Japão")
plt.title("Média de Suicídios por Ano (Brasil vs Japão)")
plt.ylabel("Média de Suicídios")
plt.xlabel("Ano")
plt.legend()
plt.xticks(rotation=45)
plt.tight_layout()
plt.savefig("grafico9.png")
plt.show()

"""**Extras:**

O gráfico que mostra a explosão no número de suicídios no Japão pela crise em 1998, que levou ao desemprego e dificuldades econômicas:
"""

explosao_num_jp = dados_jp[(dados["sex"] == "male") & (dados["year"] >= 1985) & (dados["year"] <= 2015)]

soma_explosao_jp = explosao_num_jp.groupby("year")["suicides_no"].sum()

soma_explosao_jp.plot(title="Suicídios no Japão (1985-2015)")
plt.savefig("grafico10.png")
plt.show()

"""A taxa de suicídio no Brasil subindo de forma consistente e linear, o que causa preocupações."""

explosao_num_br = dados_brasil[(dados["sex"] == "male") & (dados["year"] >= 1985) & (dados["year"] <= 2015)]

soma_explosao_br = explosao_num_br.groupby("year")["suicides_no"].sum()

soma_explosao_br.plot(title="Suicídios no Brasil (1985-2015)")
plt.savefig("grafico11.png")
plt.show()