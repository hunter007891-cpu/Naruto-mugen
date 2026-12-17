# Revisão experimental de combate

Esta branch contém fontes de desenvolvimento. A instalação 0.28 e os guias anteriores descrevem o motor antigo. Trabalhe em uma cópia isolada do ambiente de compilação. O script de empacotamento ainda usa o ID da 0.28. Não misture os bancos das duas versões.

## Alterações

- O motor deixou de escolher continuações por posição na tabela, aproximar os personagens depois de um acerto, prolongar o atordoamento para encaixar sequências e cancelar qualquer acerto em pulo ou especial. As exceções de dano direto, avanços específicos e retenções artificiais de quadros foram retiradas.
- Foram retiradas rotinas manuais de clones e gancho, composições artificiais de sprites e concatenação de animações de estados diferentes. Isso deixa golpes indisponíveis quando o original precisa de helpers ou transições ainda não executadas. Os arquivos de origem permanecem intactos.
- contact_rules.py agrupa condições repetidas e separa alternativas numeradas. O subconjunto humano aceita comandos a, b, c e condições simples de contato. Cada ligação guarda um destino para acerto e outro para defesa. Expressões não reconhecidas descartam a alternativa. Não há execução completa do CNS. Um controlador não suportado ainda pode mudar a prioridade do comportamento original.
- No Naruto Kid, o estado 200 permite 210 com a após contato e 310 com b após acerto. O estado 210 permite 620 com b após acerto. A transição para 410 com c fica de fora porque o destino não está entre os registros disponíveis. Consulte [a tabela completa](CONTATOS.md).

## Testes no computador

Com os arquivos originais extraídos e slots produzido por src/roster.c, use um diretório novo para o resultado. ROOT aponta para a pasta do jogo e OUT para esse diretório.

```sh
bash ps3/check.sh
python3 -B ps3/combat_assets.py "$ROOT" "$ROOT" "$OUT" <slots
python3 -B ps3/awakening.py "$ROOT" "$OUT"
python3 -B ps3/contact_rules.py "$OUT"
python3 -B ps3/audit_contacts.py "$OUT" <slots >CONTATOS.md
python3 -B ps3/check_all_contacts.py "$OUT"
```

Os 134 lutadores foram reconvertidos. A auditoria encontrou 117 com ligações e 17 sem ligações compiladas. O teste de bordas registrou 1.155 posições de ataque e 3.466 pares espelhados. A simulação check_roster.py usou entries.bin e casts.gz da 0.28 apenas como dados auxiliares e realizou 3.125.952 comparações de poses. Os testes de sequências foram alterados porque antes exigiam transições universais e danos fixos. O cache antigo foi rejeitado pelo verificador.

## Pendências

A escolha inicial de ataques e especiais ainda depende de regras do port. Faltam interpretação geral de CMD, variáveis, helpers, projéteis, efeitos, sons e condições temporais. Os limites de 13 movimentos, a seleção de formas, regras de guarda, comandos direcionais e IA ainda diferem do original. As mudanças não resolvem carregamento bruto no console, paralaxe ou validação de memória. Sem PKG novo ou validação desta branch no RPCS3 ou PS3.
