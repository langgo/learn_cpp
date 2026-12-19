use axum::{
    Router,
    body::{Body, to_bytes},
    extract::{MatchedPath, Request},
    http::{HeaderValue, request::Builder},
    middleware::{self, Next},
    response::Response,
    routing::get,
};
use tower::ServiceExt;

async fn measure(request: Request, next: Next) -> Response {
    let label = request.extensions().get::<MatchedPath>()
        .and_then(|path| HeaderValue::from_str(path.as_str()).ok());
    let mut response = next.run(request).await;
    if let Some(label) = label {
        response.headers_mut().insert("x-metric-route", label);
    }
    response
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new().nest("/reports", Router::new().route("/{id}", get(|| async { "report" })))
        .layer(middleware::from_fn(measure));
    for path in ["/reports/7", "/reports/8?view=brief", "/missing"] {
        let request = Builder::new().uri(path).body(Body::empty()).unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        let status = response.status();
        let label = response.headers().get("x-metric-route")
            .map(|value| value.to_str().unwrap()).unwrap_or("<none>").to_owned();
        let bytes = to_bytes(response.into_body(), 64).await.unwrap();
        println!("{path} status={} label={label} body={:?}", status.as_u16(), std::str::from_utf8(&bytes).unwrap());
    }
}
