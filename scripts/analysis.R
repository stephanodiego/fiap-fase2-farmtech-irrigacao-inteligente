# Exemplo simples de apoio à decisão usando média móvel
umid <- c(48, 46, 44, 43, 41, 39, 38, 37, 36, 35)

UMID_BASE_ON <- 45
UMID_PH_ON   <- 35
UMID_NPK_ON  <- 30
UMID_RAIN_ON <- 25

limiar_on <- UMID_BASE_ON

roll_mean <- function(x, k) sapply(seq_along(x), function(i) {
  j <- max(1, i-k+1):i
  mean(x[j])
})

m5 <- roll_mean(umid, 5)
decisao <- tail(m5, 1) < limiar_on
cat("MediaMovel5=", tail(m5,1), " Limiar=", limiar_on, " -> irrigar? ", decisao, "\n")
