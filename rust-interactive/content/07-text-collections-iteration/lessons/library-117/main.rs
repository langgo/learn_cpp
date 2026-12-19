fn split_keep(tokens: &[&str]) -> Vec<String> {
    let mut iter = tokens.iter().copied().peekable();
    let mut out = Vec::new();
    loop {
        let mut seg = String::new();
        while let Some(tok) = iter.next_if(|t| *t != ";") {
            seg.push_str(tok);
        }
        out.push(seg);
        if iter.next().is_none() {
            break;
        }
    }
    out
}

fn main() {
    let tokens = ["a", ";", ";", "b", ";"];
    println!("split={:?}", split_keep(&tokens));
    let mut peekable = ["x", ";", "y"].into_iter().peekable();
    println!("peek={:?}", peekable.peek());
    println!("peek2={:?}", peekable.peek());
    println!("mismatch={:?} still={:?}", peekable.next_if(|t| *t == ";"), peekable.peek());
}
