# ANC_PEL2019_MEMPHIS_TESTES

Repositório para a manutenção de código atinente a testes realizados com a plataforma de simulação de MPSoCs MEMPHIS, do [GAPH/PUC-RS](https://www.inf.pucrs.br/hemps/memphis.html)

---

A montagem de arquivos de cenário, *testcase* e código atinente às tarefas estão eventualmente automatizadas ou semiautomatizadas por meio de scripts Python e, antes disso, scripts Bash.

Para a execução dos testes, uma vez configurada a MEMPHIS, deve-se executar o script Bash atinente ao experimento, que contém as instruções necessárias para a organização dos arquivos relacionados ao experimento e evocação da MEMPHIS. Por exemplo:

```bash
$ bash ./teste01_pooling.sh
```

Os arquivos fonte em C têm campos marcados para a referência dos scripts de montagem, usando a sintaxe `#nome-do-campo#`. Por exemplo: 

```C
const int IDENTIFIER = #identificador# ;
const int DIM_SQUARE_KERNEL = #dim_square_kernel#;
const int DIM_SQUARE_IMAGE = #dim_square_image#;
```

...que, depois de editados pelos scripts de montagem, pode ficar eventualmente assim, no arquivo de destino (lembrando que os fontes em C pelos scripts de montagem mas os arquivos YAML, eventualmente sim)...

```C
const int IDENTIFIER = 1 ;
const int DIM_SQUARE_KERNEL = 3 ;
const int DIM_SQUARE_IMAGE = 100; 
```

Os arquivos YAML eventualmente recebem campos notados do mesmo modo, porém usando o símbolo % em lugar de #, dado que este último é marcador de comentários no léxico YAML.

O fluxo de trabalho, e consequente hierarquia de edição, é:

1. Escrever o código básico das tarefas (em C), usando-se os campos marcados como denotado acima. Estes deverão estar no diretório denotado pela variável de ambiente `$MEMPHIS_HOME`, cuja configuração e uso são descritos no manual de utilização da MEMPHIS.
2. Configuração dos scripts Python responsáveis por complementar a configuração do experimento, em especial os arquivos YAML que definem cenários e *testcases*.
3. Configuração dos scripts Bash que eventualmente farão a substituição dos valores dos campos marcados no código em C e YAML, ou evocação dos scripts Python para realizar a tarefa, e posterior animação do experimento evocando as ferramentas da MEMPHIS para a construção do *testcase* do experimento, a geração das aplicações e subsequente execução das aplicações na plataforma.

Ainda sobre o item 3: a implementação dos testes é feita mediante a introdução e eventual modificação dos arquivos de código-fonte associados às tarefas, bem como dos arquivos de configuração de cenário e testcase, para posterior geração e execução dos cenários usando o ferramental específico distribuído com a plataforma Memphis. Por conveniência, utilizamos scripts para o shell de comandos Bash para automatizar a construção, organização e posterior submissão à plataforma para execução, destes arquivos.

Divirtamo-nos! :nerd_face: 

---

