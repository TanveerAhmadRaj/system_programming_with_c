int main(void)
{
	int *old = malloc(sizeof(int));
	*old = 100;
	printf("old = %d\n", *old);

	free(old); // check out... lekin chaabi (old) jeb mein reh gayi 🔑

	int *balance = malloc(sizeof(int)); // naya mehman: kisi ka bank balance 💰
	*balance = 500;
	printf("balance = %d\n", *balance);

	*old = 0; // ❌ purani chaabi se andar ghus kar 0 likh diya!

	printf("balance after = %d\n", *balance);

	printf("old = %p, balance = %p\n", (void *)old, (void *)balance);
	free(balance);
	return 0;
}