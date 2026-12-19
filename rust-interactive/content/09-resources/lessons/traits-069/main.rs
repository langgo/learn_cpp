trait Render {
    fn render(&self) -> String;
}

struct Label<'a>(&'a str);

impl Render for Label<'_> {
    fn render(&self) -> String {
        format!("[{}]", self.0)
    }
}

fn make<'a>(text: &'a str) -> Box<dyn Render + 'a> {
    Box::new(Label(text))
}

fn main() {
    let title = String::from("daily");
    let render = make(&title);
    println!("{}", render.render());
}
