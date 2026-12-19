struct Parser;

impl Parser {
    fn parse(&self, raw: &str) -> String {
        format!("id:{raw}")
    }
}

trait ParseRaw {
    fn parse(raw: &str) -> String;
}

impl ParseRaw for Parser {
    fn parse(raw: &str) -> String {
        format!("<{raw}>")
    }
}

fn main() {
    let parser = Parser;
    println!("method={}", parser.parse("42"));
    println!("assoc={}", Parser::parse(&parser, "42"));
    println!("trait={}", <Parser as ParseRaw>::parse("42"));
}
