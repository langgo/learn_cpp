struct Draft;
struct Published;
#[allow(dead_code)]
struct Article<S> { title: String, state: S }
impl Article<Draft> {
    fn new(title: &str) -> Self { Self { title: String::from(title), state: Draft } }
    fn publish(self) -> Article<Published> {
        Article { title: self.title, state: Published }
    }
}
impl Article<Published> {
    fn label(&self) -> String { format!("published:{}", self.title) }
}
fn main() {
    let draft = Article::new("Rust");
    let published = draft.publish();
    println!("{}", published.label());
}
