using Documenter
using JuliaAutosarFunctions

makedocs(sitename="My Documentation",
        remotes=nothing        
)
#=
makedocs(sitename="My Documentation",
    format = Documenter.HTML(
        prettyurls = get(ENV, "CI", nothing) == "true"
    )
)
=#