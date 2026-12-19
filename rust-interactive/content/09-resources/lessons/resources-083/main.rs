use std::error::Error;
use std::fmt;
use std::io;

#[derive(Debug)]
struct Deadline { at: u16 }

impl fmt::Display for Deadline {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "deadline {}", self.at)
    }
}

impl Error for Deadline {}

#[derive(Debug)]
struct ReadFailure { cause: Deadline }

impl fmt::Display for ReadFailure {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "read failed: {}", self.cause)
    }
}

impl Error for ReadFailure {
    fn source(&self) -> Option<&(dyn Error + 'static)> {
        Some(&self.cause)
    }
}

fn main() {
    let wrapped = io::Error::new(io::ErrorKind::TimedOut, Deadline { at: 3 });
    println!("kind={:?}", wrapped.kind());
    println!("display={wrapped}");
    println!("payload={}", wrapped.get_ref().expect("payload"));
    let outer = io::Error::new(io::ErrorKind::Other, ReadFailure { cause: Deadline { at: 4 } });
    println!("outer_kind={:?}", outer.kind());
    println!("outer_source={:?}", outer.source().map(|e| e.to_string()));
    let inner = wrapped.into_inner().expect("inner");
    let deadline = inner.downcast::<Deadline>().expect("deadline");
    println!("inner_at={}", deadline.at);
}
