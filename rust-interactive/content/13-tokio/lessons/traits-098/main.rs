trait Fetcher {
    async fn fetch(&self, key: &str) -> String;
}
struct Memory;
impl Fetcher for Memory {
    async fn fetch(&self, key: &str) -> String {
        format!("value:{key}")
    }
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let fetcher = Memory;
    println!("{}", fetcher.fetch("a").await);
    println!("{}", fetch_generic(&fetcher).await);
}
async fn fetch_generic<F: Fetcher>(f: &F) -> String {
    f.fetch("b").await
}
